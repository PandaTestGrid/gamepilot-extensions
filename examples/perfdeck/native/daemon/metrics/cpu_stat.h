#ifndef HAPPY_ANDROID_DAEMON_CPU_STAT_H
#define HAPPY_ANDROID_DAEMON_CPU_STAT_H

#include "base_metric_stat.h"

#include <cstdint>
#include <map>
#include <mutex>
#include <string>
#include <vector>

class CpuStat : public BaseMetricStat {
 public:
  CpuStat() = default;
  ~CpuStat() override = default;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance& perf) override;

  void set_package_name(const std::string& package_name);

 private:
  struct CpuTimes {
    uint64_t user = 0;
    uint64_t nice = 0;
    uint64_t system = 0;
    uint64_t idle = 0;
    uint64_t iowait = 0;
    uint64_t irq = 0;
    uint64_t softirq = 0;

    uint64_t total() const {
      return user + nice + system + idle + iowait + irq + softirq;
    }
    uint64_t busy() const { return user + nice + system + irq + softirq; }
  };

  void reset_baseline_locked();
  std::vector<int> find_pids() const;
  bool read_cpu_times(CpuTimes& total, std::map<int, CpuTimes>& cores) const;
  bool read_process_times(const std::vector<int>& pids, uint64_t& out_busy) const;
  std::vector<int> read_present_core_ids() const;

  bool enabled_ = false;
  bool has_baseline_ = false;
  std::string package_name_;
  CpuTimes prev_total_{};
  std::map<int, CpuTimes> prev_cores_;
  uint64_t prev_process_busy_ = 0;
  std::vector<int> prev_pids_;
  std::mutex mutex_;
};

#endif  // HAPPY_ANDROID_DAEMON_CPU_STAT_H
