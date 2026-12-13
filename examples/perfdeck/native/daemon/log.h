#ifndef HAPPY_PERF_DAEMON_LOG_H
#define HAPPY_PERF_DAEMON_LOG_H

#define PERFDECK_LOG_PREFIX "[PerfDeckDaemon] "

#include "log_client.h"

#ifdef __ANDROID__
#include <android/log.h>

#define PERFDECK_LOG_TAG "PerfDeckDaemon"

#define info_log(fmt, ...)                                                                                             \
  do {                                                                                                                 \
    __android_log_print(ANDROID_LOG_INFO, PERFDECK_LOG_TAG, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                 \
    perfdeck_forward_logf(ANDROID_LOG_INFO, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                                 \
  } while (0)
#define error_log(fmt, ...)                                                                                          \
  do {                                                                                                                 \
    __android_log_print(ANDROID_LOG_ERROR, PERFDECK_LOG_TAG, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                \
    perfdeck_forward_logf(ANDROID_LOG_ERROR, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                                  \
  } while (0)
#define debug_log(fmt, ...)                                                                                          \
  do {                                                                                                                 \
    __android_log_print(ANDROID_LOG_DEBUG, PERFDECK_LOG_TAG, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                \
    perfdeck_forward_logf(ANDROID_LOG_DEBUG, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                                \
  } while (0)

#else
/* 非 Android（如本地调试）时输出到 stderr，保留相同前缀 */
#include <cstdio>

// 与 Android 的 log 级别数值一致，便于客户端解析
#define PERFDECK_LOG_LEVEL_INFO 4
#define PERFDECK_LOG_LEVEL_ERROR 6
#define PERFDECK_LOG_LEVEL_DEBUG 3

#define info_log(fmt, ...)                                                                                           \
  do {                                                                                                                 \
    std::fprintf(stderr, PERFDECK_LOG_PREFIX fmt "\n", ##__VA_ARGS__);                                                  \
    perfdeck_forward_logf(PERFDECK_LOG_LEVEL_INFO, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                         \
  } while (0)
#define error_log(fmt, ...)                                                                                          \
  do {                                                                                                                 \
    std::fprintf(stderr, PERFDECK_LOG_PREFIX fmt "\n", ##__VA_ARGS__);                                                \
    perfdeck_forward_logf(PERFDECK_LOG_LEVEL_ERROR, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                      \
  } while (0)
#define debug_log(fmt, ...)                                                                                          \
  do {                                                                                                                 \
    std::fprintf(stderr, PERFDECK_LOG_PREFIX fmt "\n", ##__VA_ARGS__);                                                \
    perfdeck_forward_logf(PERFDECK_LOG_LEVEL_DEBUG, PERFDECK_LOG_PREFIX fmt, ##__VA_ARGS__);                      \
  } while (0)
#endif

#endif /* HAPPY_PERF_DAEMON_LOG_H */
