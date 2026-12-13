#include "adreno_counter_registry.h"

#include "kgsl_axx_metrics.h"
#include "kgsl_util.h"
#include "log.h"
#include "msm_kgsl.h"

#include <cinttypes>

AdrenoCounterRegistry::~AdrenoCounterRegistry() { shutdown(); }

bool AdrenoCounterRegistry::CounterKey::operator<(
    const CounterKey &other) const {
  if (group_id != other.group_id) {
    return group_id < other.group_id;
  }
  return countable < other.countable;
}

void AdrenoCounterRegistry::CounterState::update(uint64_t value) {
  previous_value = current_value;
  current_value = value;
}

bool AdrenoCounterRegistry::CounterState::has_delta() const {
  return previous_value != kInvalidValue && current_value != kInvalidValue &&
         current_value >= previous_value;
}

uint64_t AdrenoCounterRegistry::CounterState::delta() const {
  if (!has_delta()) {
    return kInvalidValue;
  }
  return current_value - previous_value;
}

bool AdrenoCounterRegistry::initialize() {
  if (initialized_) {
    return true;
  }
  if (!perf_counter_.open()) {
    return false;
  }
  initialized_ = true;
  return true;
}

void AdrenoCounterRegistry::shutdown() {
  if (initialized_) {
    for (const auto &entry : counters_) {
      perf_counter_.put(entry.second.group_id, entry.second.countable);
    }
  }
  counters_.clear();
  read_requests_.clear();
  last_timespan_seconds_ = 0.0;
  initialized_ = false;
  perf_counter_.close();
}

bool AdrenoCounterRegistry::is_initialized() const { return initialized_; }

bool AdrenoCounterRegistry::register_timebase_counter() {
  return register_counter("ALWAYSON", 0);
}

bool AdrenoCounterRegistry::register_metric(AdrenoMetricBase &metric) {
  metric.set_counter_registry(this);
  for (const auto &counter : metric.required_counters()) {
    if (!register_counter(counter.group_name, counter.countable)) {
      error_log("AdrenoCounterRegistry: register counter failed (%s:%u)",
                counter.group_name.c_str(), counter.countable);
    }
  }
  return true;
}

void AdrenoCounterRegistry::unregister_metric(AdrenoMetricBase &metric) {
  for (const auto &counter : metric.required_counters()) {
    unregister_counter(counter.group_name, counter.countable);
  }
  metric.set_counter_registry(nullptr);
}

void AdrenoCounterRegistry::unregister_counter(const std::string &group_name,
                                               uint32_t countable) {
  const int gid = group_name_to_id(group_name);
  if (gid < 0) {
    return;
  }
  unregister_counter(static_cast<uint32_t>(gid), countable);
}

void AdrenoCounterRegistry::unregister_counter(uint32_t group_id,
                                               uint32_t countable) {
  if (!initialized_) {
    return;
  }
  const CounterKey key{group_id, countable};
  auto it = counters_.find(key);
  if (it == counters_.end()) {
    return;
  }
  if (it->second.ref_count <= 1) {
    perf_counter_.put(group_id, countable);
    counters_.erase(it);
  } else {
    --it->second.ref_count;
  }
  rebuild_read_requests();
}

bool AdrenoCounterRegistry::sample() {
  if (!initialized_ || read_requests_.empty()) {
    return false;
  }

  std::vector<uint64_t> values;
  if (!perf_counter_.read(read_requests_, values) ||
      values.size() != read_requests_.size()) {
    return false;
  }

  for (size_t i = 0; i < read_requests_.size(); ++i) {
    const CounterKey key{read_requests_[i].group_id,
                         read_requests_[i].countable};
    auto it = counters_.find(key);
    if (it != counters_.end()) {
      it->second.update(values[i]);
    }
  }

  last_timespan_seconds_ = 0.0;
  const CounterState *always_on =
      find_counter(KGSL_PERFCOUNTER_GROUP_ALWAYSON, 0);
  if (always_on != nullptr && always_on->has_delta()) {
    last_timespan_seconds_ =
        static_cast<double>(always_on->delta()) / kAlwaysOnFrequency;
  }
  return true;
}

double AdrenoCounterRegistry::last_timespan_seconds() const {
  return last_timespan_seconds_;
}

uint64_t AdrenoCounterRegistry::current_value(const std::string &group_name,
                                              uint32_t countable) const {
  const CounterState *counter = find_counter(group_name, countable);
  return counter != nullptr ? counter->current_value
                            : CounterState::kInvalidValue;
}

uint64_t AdrenoCounterRegistry::delta_value(const std::string &group_name,
                                            uint32_t countable) const {
  const CounterState *counter = find_counter(group_name, countable);
  return counter != nullptr ? counter->delta() : CounterState::kInvalidValue;
}

bool AdrenoCounterRegistry::register_counter(const std::string &group_name,
                                             uint32_t countable) {
  const int group_id = group_name_to_id(group_name);
  if (group_id < 0) {
    error_log("AdrenoCounterRegistry: unknown counter group %s",
              group_name.c_str());
    return false;
  }
  return register_counter(static_cast<uint32_t>(group_id), countable);
}

bool AdrenoCounterRegistry::register_counter(uint32_t group_id,
                                             uint32_t countable) {
  if (!initialize()) {
    return false;
  }

  const CounterKey key{group_id, countable};
  auto it = counters_.find(key);
  if (it != counters_.end()) {
    ++it->second.ref_count;
    return true;
  }

  uint32_t offset = 0;
  uint32_t offset_hi = 0;
  if (!perf_counter_.get(group_id, countable, offset, offset_hi)) {
    error_log("AdrenoCounterRegistry: register counter failed (%u:%u)",
              group_id, countable);
    return false;
  }

  CounterState state;
  state.group_id = group_id;
  state.countable = countable;
  state.offset = offset;
  state.offset_hi = offset_hi;
  state.ref_count = 1;
  counters_.emplace(key, state);
  rebuild_read_requests();
  return true;
}

int AdrenoCounterRegistry::group_name_to_id(
    const std::string &group_name) const {
  return ::group_name_to_id(group_name);
}

const AdrenoCounterRegistry::CounterState *
AdrenoCounterRegistry::find_counter(uint32_t group_id,
                                    uint32_t countable) const {
  const auto it = counters_.find(CounterKey{group_id, countable});
  return it != counters_.end() ? &it->second : nullptr;
}

const AdrenoCounterRegistry::CounterState *
AdrenoCounterRegistry::find_counter(const std::string &group_name,
                                    uint32_t countable) const {
  const int group_id = group_name_to_id(group_name);
  return group_id >= 0
             ? find_counter(static_cast<uint32_t>(group_id), countable)
             : nullptr;
}

void AdrenoCounterRegistry::rebuild_read_requests() {
  read_requests_.clear();
  read_requests_.reserve(counters_.size());
  for (const auto &entry : counters_) {
    read_requests_.push_back(
        KgslPerfCounterReq{entry.second.group_id, entry.second.countable});
  }
}
