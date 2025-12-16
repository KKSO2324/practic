#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <json-c/json.h>

static const char* level_to_str(int level) {
    switch (level) {
        case 0: return "DEBUG";
        case 1: return "INFO";
        case 2: return "WARN";
        case 3: return "ERROR";
        case 4: return "CRITICAL";
        default: return "INFO";
    }
}

static int get_proc_name(char* out, size_t out_sz) {
    FILE* f = fopen("/proc/self/comm", "r");
    if (f == NULL) {
        snprintf(out, out_sz, "pid-%d", (int)getpid());
        return -1;
    }
    if (fgets(out, (int)out_sz, f) == NULL) {
        fclose(f);
        snprintf(out, out_sz, "pid-%d", (int)getpid());
        return -1;
    }
    fclose(f);
    out[strcspn(out, "\r\n")] = '\0';
    return 0;
}

int mysyslog_plugin_write(const char* msg, int level, const char* path) {
    if (msg == NULL || path == NULL) {
        errno = EINVAL;
        return -1;
    }

    FILE* fp = fopen(path, "a");
    if (fp == NULL) {
        return -1;
    }

    time_t ts = time(NULL);
    char proc[64];
    (void)get_proc_name(proc, sizeof(proc));

    json_object* o = json_object_new_object();
    json_object_object_add(o, "timestamp", json_object_new_int64((int64_t)ts));
    json_object_object_add(o, "log_level", json_object_new_string(level_to_str(level)));
    json_object_object_add(o, "process", json_object_new_string(proc));
    json_object_object_add(o, "message", json_object_new_string(msg));

    const char* s = json_object_to_json_string_ext(o, JSON_C_TO_STRING_PLAIN);
    fprintf(fp, "%s\n", s);

    json_object_put(o);
    fclose(fp);
    return 0;
}
