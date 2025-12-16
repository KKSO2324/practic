#define _GNU_SOURCE
#include "mysyslog.h"

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static volatile sig_atomic_t g_stop = 0;
static volatile sig_atomic_t g_reload = 0;

static void on_sigterm(int s) { (void)s; g_stop = 1; }
static void on_sighup(int s)  { (void)s; g_reload = 1; }

struct cfg {
    char path[256];
    int driver;
    int format;
    int interval_sec;
};

static void cfg_default(struct cfg* c) {
    snprintf(c->path, sizeof(c->path), "/var/log/mysyslog.log");
    c->driver = MYSYSLOG_DRIVER_TEXT;
    c->format = MYSYSLOG_FORMAT_TEXT;
    c->interval_sec = 5;
}

static void cfg_load(const char* fn, struct cfg* c) {
    FILE* f = fopen(fn, "r");
    if (!f) return;

    char line[512];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        char* eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char* key = line;
        char* val = eq + 1;
        val[strcspn(val, "\r\n")] = '\0';

        if (strcmp(key, "path") == 0) {
            snprintf(c->path, sizeof(c->path), "%s", val);
        } else if (strcmp(key, "driver") == 0) {
            c->driver = atoi(val);
        } else if (strcmp(key, "format") == 0) {
            c->format = atoi(val);
        } else if (strcmp(key, "interval_sec") == 0) {
            c->interval_sec = atoi(val);
        }
    }
    fclose(f);
}

static void daemonize(void) {
    pid_t pid = fork();
    if (pid < 0) exit(1);
    if (pid > 0) exit(0);

    if (setsid() < 0) exit(1);

    pid = fork();
    if (pid < 0) exit(1);
    if (pid > 0) exit(0);

    umask(0);
    chdir("/");

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
}

int main(void) {
    struct cfg c;
    cfg_default(&c);
    cfg_load("/etc/mysyslog/mysyslog.cfg", &c);

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_sigterm;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);

    sa.sa_handler = on_sighup;
    sigaction(SIGHUP, &sa, NULL);

    daemonize();

    int counter = 0;
    while (!g_stop) {
        if (g_reload) {
            g_reload = 0;
            cfg_default(&c);
            cfg_load("/etc/mysyslog/mysyslog.cfg", &c);
        }

        int level = counter % 5;
        char msg[128];
        snprintf(msg, sizeof(msg), "daemon tick %d", counter);

        (void)mysyslog(msg, level, c.driver, c.format, c.path);

        counter++;
        sleep((unsigned)c.interval_sec);
    }

    return 0;
}
