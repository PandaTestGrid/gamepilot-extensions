#ifndef HAPPY_ANDROID_DAEMON_TIME_UTIL_H
#define HAPPY_ANDROID_DAEMON_TIME_UTIL_H

#include <cstdint>

namespace time_util {

// CLOCK_REALTIME：自 1970-01-01 UTC 起的日历时间，纳秒（与 protobuf timestamp 对齐）
int64_t now_unix_ns();

// CLOCK_MONOTONIC：单调时间，纳秒（常见与 SF / FrameTracker 时间轴同量级，可与 Unix 时间对照使用）
int64_t monotonic_ns();

} // namespace time_util

#endif // HAPPY_ANDROID_DAEMON_TIME_UTIL_H
