#pragma once

enum log_level {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
};

#define log_debug(fmt, ...)                                                    \
    log_write(LOG_LEVEL_DEBUG, __FILE__, fmt, ##__VA_ARGS__)
#define log_info(fmt, ...)                                                     \
    log_write(LOG_LEVEL_INFO, __FILE__, fmt, ##__VA_ARGS__)
#define log_warn(fmt, ...)                                                     \
    log_write(LOG_LEVEL_WARN, __FILE__, fmt, ##__VA_ARGS__)
#define log_error(fmt, ...)                                                    \
    log_write(LOG_LEVEL_ERROR, __FILE__, fmt, ##__VA_ARGS__)

void log_write(enum log_level level, const char *tag, const char *fmt, ...);
