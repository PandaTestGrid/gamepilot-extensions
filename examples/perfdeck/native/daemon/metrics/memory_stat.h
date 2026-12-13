#ifndef HAPPY_ANDROID_DAEMON_MEMORY_STAT_H
#define HAPPY_ANDROID_DAEMON_MEMORY_STAT_H

#include "base_metric_stat.h"

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

enum class MemoryBackend {
  unknown,
  smaps_rollup,
  smaps,
  dex,
  dumpsys,
  unavailable,
};

class MemoryStat : public BaseMetricStat {
 public:
  MemoryStat() = default;
  ~MemoryStat() override = default;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance& perf) override;

  void set_package_name(const std::string& package_name);

 private:
  std::vector<int> find_pids() const;
  void detect_backend_locked(const std::vector<int>& pids);
  int64_t read_pss_locked(const std::vector<int>& pids) const;

  bool enabled_ = false;
  std::string package_name_;
  MemoryBackend backend_ = MemoryBackend::unknown;
  std::mutex mutex_;
};

#endif  // HAPPY_ANDROID_DAEMON_MEMORY_STAT_H
