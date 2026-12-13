#include "time_util.h"

#include <time.h>

namespace time_util {

namespace {

int64_t clock_gettime_ns(clockid_t clock_id) {
  struct timespec ts {};
  if (clock_gettime(clock_id, &ts) != 0) {
    return 0;
  }
  return static_cast<int64_t>(ts.tv_sec) * 1000000000LL +
         static_cast<int64_t>(ts.tv_nsec);
}

} // namespace

int64_t now_unix_ns() { return clock_gettime_ns(CLOCK_REALTIME); }

int64_t monotonic_ns() { return clock_gettime_ns(CLOCK_MONOTONIC); }

} // namespace time_util
