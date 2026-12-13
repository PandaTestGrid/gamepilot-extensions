#ifndef HAPPY_ANDROID_DAEMON_DEVICE_UTIL_H
#define HAPPY_ANDROID_DAEMON_DEVICE_UTIL_H

// 返回当前设备的 Android SDK 版本号（缓存），读取失败返回 0。
int android_sdk_version();

#endif  // HAPPY_ANDROID_DAEMON_DEVICE_UTIL_H
