#define _GNU_SOURCE
#include "mysyslog.h"

#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>

static const char* plugin_path_by_driver(int driver, int format) {
    (void)format;
    switch (driver) {
        case MYSYSLOG_DRIVER_TEXT:
            return "/usr/lib/mysyslog/libmysyslog-text.so";
        case MYSYSLOG_DRIVER_JSON:
            return "/usr/lib/mysyslog/libmysyslog-json.so";
        default:
            return NULL;
    }
}

int mysyslog(const char* msg, int level, int driver, int format, const char* path) {
    const char* so_path = plugin_path_by_driver(driver, format);
    if (so_path == NULL || msg == NULL || path == NULL) {
        errno = EINVAL;
        return -1;
    }

    void* h = dlopen(so_path, RTLD_NOW);
    if (h == NULL) {
        fprintf(stderr, "dlopen(%s) failed: %s\n", so_path, dlerror());
        errno = ENOENT;
        return -1;
    }

    dlerror();
    mysyslog_plugin_write_fn fn =
        (mysyslog_plugin_write_fn)dlsym(h, "mysyslog_plugin_write");
    const char* e = dlerror();
    if (e != NULL || fn == NULL) {
        fprintf(stderr, "dlsym failed: %s\n", e ? e : "unknown");
        dlclose(h);
        errno = ENOSYS;
        return -1;
    }

    int rc = fn(msg, level, path);
    dlclose(h);
    return rc;
}
