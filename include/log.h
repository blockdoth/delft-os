#ifndef LOG_H
#define LOG_H

#include "stdlib/format.h"

#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARN 2
#define LOG_LEVEL_ERROR 3

#define LEVEL LOG_LEVEL_DEBUG


#define dlog(fmt, ...) \
    do { \
        if (LEVEL <= LOG_LEVEL_DEBUG) { \
            println(fmt, ##__VA_ARGS__); \
        } \
    } while (0)

#define log(fmt, ...) \
    do { \
        if (LEVEL <= LOG_LEVEL_INFO) { \
            println(fmt, ##__VA_ARGS__); \
        } \
    } while (0)

#define warn(fmt, ...) \
    do { \
        if (LEVEL <= LOG_LEVEL_WARN) { \
            println(fmt, ##__VA_ARGS__); \
        } \
    } while (0)

#define error(fmt, ...) \
    do { \
        if (LEVEL <= LOG_LEVEL_ERROR) { \
            println(fmt, ##__VA_ARGS__); \
        } \
    } while (0)

#endif //LOG_H
