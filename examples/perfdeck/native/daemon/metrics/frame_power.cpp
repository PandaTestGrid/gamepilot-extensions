#include "frame_power.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace {
constexpr int64_t k_max_pair_delta_ns = 1000000000LL;

bool within_pair_window(int64_t a, int64_t b) {
  const int64_t d = a > b ? a - b : b - a;
  return d <= k_max_pair_delta_ns;
}
} // namespace

FramePowerStat::FramePowerStat() = default;

FramePowerStat::~FramePowerStat() = default;

void FramePowerStat::enable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = true;
}

void FramePowerStat::disable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = false;
  has_last_fps_ = false;
  has_last_power_ = false;
}

void FramePowerStat::update(perfdeck::Performance & /*perf*/) {}

void FramePowerStat::reset() {
  std::lock_guard<std::mutex> lock(mutex_);
  has_last_fps_ = false;
  has_last_power_ = false;
}

void FramePowerStat::fill_frame_power_out(const FpsLeg &f, const PowerLeg &p,
                                          perfdeck::Performance *out) {
  if (!out) {
    return;
  }
  const int fc = std::max(1, f.frames);
  out->Clear();
  out->set_timestamp(f.ts);
  out->mutable_framepower()->set_framepower(p.w / static_cast<double>(fc));
}

void FramePowerStat::on_fps_sample(const perfdeck::Performance &fps_perf,
                                   DispatchFn send_performance) {
  if (!send_performance) {
    return;
  }
  perfdeck::Performance built;
  bool send_it = false;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!enabled_) {
      return;
    }
    if (!fps_perf.has_fpsstat()) {
      return;
    }
    const auto &fs = fps_perf.fpsstat();
    if (fs.fps() <= 0) {
      return;
    }
    const int n = fs.frames_size();
    if (n <= 0) {
      return;
    }
    const int64_t ts = fps_perf.timestamp();
    const FpsLeg cur{ts, n};
    // 用最近一次功耗配当前帧窗口，但间隔不能超过 1s。
    if (has_last_power_ && within_pair_window(ts, last_power_.ts)) {
      fill_frame_power_out(cur, last_power_, &built);
      send_it = true;
    } else {
      last_fps_ = cur;
      has_last_fps_ = true;
    }
  }
  if (send_it) {
    send_performance(built);
  }
}

void FramePowerStat::on_power_sample(const perfdeck::Performance &power_perf,
                                     DispatchFn send_performance) {
  if (!send_performance) {
    return;
  }
  perfdeck::Performance built;
  bool send_it = false;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!enabled_) {
      return;
    }
    if (!power_perf.has_power()) {
      return;
    }
    const double w = power_perf.power().power();
    if (!std::isfinite(w)) {
      return;
    }
    const int64_t ts = power_perf.timestamp();
    const PowerLeg cur{ts, w};
    last_power_ = cur;
    has_last_power_ = true;
    if (has_last_fps_ && within_pair_window(last_fps_.ts, ts)) {
      fill_frame_power_out(last_fps_, cur, &built);
      has_last_fps_ = false;
      send_it = true;
    } else if (has_last_fps_ && !within_pair_window(last_fps_.ts, ts)) {
      has_last_fps_ = false;
    }
  }
  if (send_it) {
    send_performance(built);
  }
}
