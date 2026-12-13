#include "device_util.h"

#include <cstdlib>
#include <mutex>
#include <sys/system_properties.h>

namespace {

int read_android_sdk_version() {
  char value[PROP_VALUE_MAX]{};
  if (__system_property_get("ro.build.version.sdk", value) <= 0) {
    return 0;
  }
  int v = atoi(value);
  return v > 0 ? v : 0;
}

}  // namespace

int android_sdk_version() {
  static int cached = -1;
  static std::once_flag flag;
  std::call_once(flag, [] { cached = read_android_sdk_version(); });
  return cached;
}
