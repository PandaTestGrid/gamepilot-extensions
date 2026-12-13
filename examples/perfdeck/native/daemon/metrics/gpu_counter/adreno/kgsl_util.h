#ifndef HAPPY_ANDROID_DAEMON_KGSL_UTIL_H
#define HAPPY_ANDROID_DAEMON_KGSL_UTIL_H

#include <string>

enum class AdrenoFamily {
  unknown = 0,
  a6x = 600,
  a7v = 702,
  a7x = 700,
  a8x = 800,
};

int group_name_to_id(const std::string &group_name);

int device_id(const std::string &device_name);

AdrenoFamily device_family(int id);

#endif // HAPPY_ANDROID_DAEMON_KGSL_UTIL_H
