#ifndef HAPPY_ANDROID_DAEMON_DEX_CLIENT_H
#define HAPPY_ANDROID_DAEMON_DEX_CLIENT_H

#include <string>

constexpr const char* kDexSockName = "happy_perf_dex";
constexpr const char* kDexFileName = "perfdeck.dex";
constexpr const char* kDexRemotePath = "/data/local/tmp/perfdeck.dex";

class DexClient {
 public:
  static std::string query(const std::string& request);
};

#endif  // HAPPY_ANDROID_DAEMON_DEX_CLIENT_H
