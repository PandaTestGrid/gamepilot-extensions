#ifndef HAPPY_ANDROID_DAEMON_ADRENO_COUNTER_REGISTRY_H
#define HAPPY_ANDROID_DAEMON_ADRENO_COUNTER_REGISTRY_H

#include "kgsl_perf_counter.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

class AdrenoMetricBase;

class AdrenoCounterRegistry {
 public:
  AdrenoCounterRegistry() = default;
  ~AdrenoCounterRegistry();

  AdrenoCounterRegistry(const AdrenoCounterRegistry &) = delete;
  AdrenoCounterRegistry &operator=(const AdrenoCounterRegistry &) = delete;

  bool initialize();
  void shutdown();
  bool is_initialized() const;

  bool register_timebase_counter();
  bool register_metric(AdrenoMetricBase &metric);
  void unregister_metric(AdrenoMetricBase &metric);
  bool sample();

  double last_timespan_seconds() const;
  uint64_t current_value(const std::string &group_name, uint32_t countable) const;
  uint64_t delta_value(const std::string &group_name, uint32_t countable) const;

private:
  struct CounterKey {
    uint32_t group_id = 0;
    uint32_t countable = 0;

    bool operator<(const CounterKey &other) const;
  };

  struct CounterState {
    uint32_t group_id = 0;
    uint32_t countable = 0;
    uint32_t offset = 0;
    uint32_t offset_hi = 0;
    uint32_t ref_count = 0;
    uint64_t previous_value = kInvalidValue;
    uint64_t current_value = kInvalidValue;

    void update(uint64_t value);
    bool has_delta() const;
    uint64_t delta() const;

    static constexpr uint64_t kInvalidValue = ~0ULL;
  };

  static constexpr double kAlwaysOnFrequency = 19200000.0;

  bool register_counter(const std::string &group_name, uint32_t countable);
  bool register_counter(uint32_t group_id, uint32_t countable);
  void unregister_counter(const std::string &group_name, uint32_t countable);
  void unregister_counter(uint32_t group_id, uint32_t countable);
  int group_name_to_id(const std::string &group_name) const;

  const CounterState *find_counter(uint32_t group_id, uint32_t countable) const;
  const CounterState *find_counter(const std::string &group_name,
                                   uint32_t countable) const;
  void rebuild_read_requests();

  KgslPerfCounter perf_counter_;
  bool initialized_ = false;
  double last_timespan_seconds_ = 0.0;
  std::map<CounterKey, CounterState> counters_;
  std::vector<KgslPerfCounterReq> read_requests_;
};

#endif // HAPPY_ANDROID_DAEMON_ADRENO_COUNTER_REGISTRY_H
