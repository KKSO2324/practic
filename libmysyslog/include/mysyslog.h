#pragma once

#ifdef __cplusplus
extern "C" {
#endif

enum mysyslog_level {
    MYSYSLOG_DEBUG = 0,
    MYSYSLOG_INFO,
    MYSYSLOG_WARN,
    MYSYSLOG_ERROR,
    MYSYSLOG_CRITICAL
};

enum mysyslog_driver {
    MYSYSLOG_DRIVER_TEXT = 1,
    MYSYSLOG_DRIVER_JSON = 2
};

enum mysyslog_format {
    MYSYSLOG_FORMAT_TEXT = 1,
    MYSYSLOG_FORMAT_JSON = 2
};

int mysyslog(const char* msg, int level, int driver, int format, const char* path);

/* Plugin ABI:
 * A plugin must export:
 *   int mysyslog_plugin_write(const char* msg, int level, const char* path);
 */
typedef int (*mysyslog_plugin_write_fn)(const char*, int, const char*);

#ifdef __cplusplus
}
#endif
