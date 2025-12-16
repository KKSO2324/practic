#include "mysyslog.h"

#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

static void usage(const char* argv0) {
    fprintf(stderr,
        "Usage: %s -m MSG -l LEVEL -d DRIVER -f FORMAT -p PATH\n"
        "  LEVEL: 0=DEBUG 1=INFO 2=WARN 3=ERROR 4=CRITICAL\n"
        "  DRIVER: 1=TEXT 2=JSON\n"
        "  FORMAT: 1=TEXT 2=JSON\n"
        "Example:\n"
        "  %s -m \"hello\" -l 1 -d 1 -f 1 -p /tmp/mysyslog.log\n",
        argv0, argv0);
}

int main(int argc, char** argv) {
    const char* msg = NULL;
    const char* path = NULL;
    int level = 1;
    int driver = 1;
    int format = 1;

    int opt;
    while ((opt = getopt(argc, argv, "m:l:d:f:p:h")) != -1) {
        switch (opt) {
            case 'm': msg = optarg; break;
            case 'l': level = atoi(optarg); break;
            case 'd': driver = atoi(optarg); break;
            case 'f': format = atoi(optarg); break;
            case 'p': path = optarg; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 2;
        }
    }

    if (msg == NULL || path == NULL) {
        usage(argv[0]);
        return 2;
    }

    if (mysyslog(msg, level, driver, format, path) != 0) {
        perror("mysyslog");
        return 1;
    }

    return 0;
}
