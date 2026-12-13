#include "fps_stat.h"
#include "file_util.h"
#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"
#include "time_util.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

constexpr uint32_t k100hzPeriodNs = 10000000;

bool is_all_digit_line(const char *buf) {
  bool has_digit = false;
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(buf);
       *p != '\0' && *p != '\n' && *p != '\r'; ++p) {
    if (!std::isdigit(*p)) {
      return false;
    }
    has_digit = true;
  }
  return has_digit;
}

std::shared_ptr<FpsLatencyCalculator>
take_from_pool(std::vector<std::shared_ptr<FpsLatencyCalculator>> &pool,
               const std::string &name) {
  for (auto it = pool.begin(); it != pool.end(); ++it) {
    if (*it && (*it)->display_layer() == name) {
      auto r = std::move(*it);
      pool.erase(it);
      return r;
    }
  }
  return nullptr;
}

} // namespace

// --- FpsLatencyCalculator ---

FpsLatencyCalculator::FpsLatencyCalculator(std::string display_layer)
    : display_layer_(std::move(display_layer)) {}

void FpsLatencyCalculator::set_pending_extra_frames_from(
    const perfdeck::FpsStat &src) {
  pending_extra_sample_frames_.clear();
  pending_extra_sample_frames_.reserve(static_cast<size_t>(src.frames_size()));
  for (int i = 0; i < src.frames_size(); ++i) {
    pending_extra_sample_frames_.push_back(src.frames(i));
  }
}

bool FpsLatencyCalculator::parse_latency_dump(FILE *fp, int64_t sample_ts_ns,
                                              int64_t time_delta,
                                              perfdeck::Performance &perf) {
  char buf[256];
  int64_t last_vsync_time = 0;
  int64_t last_enqueue_time = 0;
  int64_t last_gpu_complete_time = 0;
  int frame_count = 0;
  int inserted_frame_count = 0;
  bool meet_last_line = false;
  bool meet_abnormal_line = false;
  int ring_latency_rows = 0;

  perfdeck::FpsStat *fps_out = perf.mutable_fpsstat();
  if (!pending_extra_sample_frames_.empty()) {
    for (const auto &pf : pending_extra_sample_frames_) {
      fps_out->add_frames()->CopyFrom(pf);
    }
    pending_extra_sample_frames_.clear();
  }
  bool has_data = fps_out->frames_size() > 0;

  for (; fgets(buf, sizeof(buf), fp) != nullptr;
       std::memset(buf, 0, sizeof(buf))) {
    if (buf[0] == '\n') {
      break;
    }

    char *ptr = buf;
    char *end = nullptr;

    int64_t enqueue_time = std::strtoll(ptr, &end, 10);
    if (ptr == end) {
      continue;
    }
    ptr = end;
    int64_t vsync_time = std::strtoll(ptr, &end, 10);
    if (ptr == end) {
      continue;
    }
    ptr = end;
    int64_t gpu_complete_time = std::strtoll(ptr, &end, 10);

    has_data = true;
    ++ring_latency_rows;

    if (!meet_abnormal_line) {
      if (vsync_time == std::numeric_limits<int64_t>::max() ||
          (last_vsync_time > 0 && vsync_time == 0)) {
        meet_abnormal_line = true;
        continue;
      }

      if (pre_last_vsync_time_ == 0) {
        last_vsync_time = vsync_time;
        last_enqueue_time = enqueue_time;
        last_gpu_complete_time = gpu_complete_time;
      } else {
        if (!meet_last_line) {
          if (vsync_time == pre_last_vsync_time_) {
            meet_last_line = true;
            last_vsync_time = pre_last_vsync_time_;
            last_enqueue_time = pre_last_enqueue_time_;
            last_gpu_complete_time = pre_last_gpu_complete_time_;
            continue;
          }
          last_vsync_time = vsync_time;
          last_enqueue_time = enqueue_time;
          last_gpu_complete_time = gpu_complete_time;
        } else {
          const int64_t wall_ts = vsync_time + time_delta;
          if (wall_ts > sample_ts_ns) {
            // 高刷下 ring 末尾若干帧的 wall
            // 时间可能晚于本次采样时刻：不计入本周期 FPS
            break;
          }

          const int64_t frame_time_ns = vsync_time - last_vsync_time;

          const bool is_inserted = enqueue_time > 0 &&
                                   enqueue_time == last_enqueue_time &&
                                   gpu_complete_time > 0 &&
                                   gpu_complete_time == last_gpu_complete_time;
          if (is_inserted) {
            inserted_frame_count++;
          } else {
            frame_count++;
          }

          perfdeck::FrameInfo *fi = fps_out->add_frames();
          fi->set_timestamp(vsync_time + time_delta);
          fi->set_duration(frame_time_ns > 0 ? frame_time_ns : 0);
          fi->set_inserted(is_inserted);

          last_vsync_time = vsync_time;
          last_enqueue_time = enqueue_time;
          last_gpu_complete_time = gpu_complete_time;
        }
      }
    }
  }

  if (!has_data) {
    return false;
  }

  if (ring_latency_rows > 0) {
    if (pre_last_vsync_time_ != 0 && !meet_last_line) {
      debug_log("fps: layer latency ring did not align with previous sample");
    }

    pre_last_vsync_time_ = last_vsync_time;
    pre_last_enqueue_time_ = last_enqueue_time;
    pre_last_gpu_complete_time_ = last_gpu_complete_time;
  }

  if (meet_last_line && last_sample_ts_ns_ != 0 && ring_latency_rows > 0) {
    const int64_t dt_ns = sample_ts_ns - last_sample_ts_ns_;
    if (dt_ns > 0) {
      const double duration_ms = static_cast<double>(dt_ns) / 1e6;
      if (duration_ms > 0.0) {
        const int total_frames = frame_count + inserted_frame_count;
        if (total_frames > 0) {
          fps_out->set_fps(static_cast<double>(total_frames) * 1000.0 /
                           duration_ms);
        }
        if (frame_count > 0) {
          fps_out->set_originfps(static_cast<double>(frame_count) * 1000.0 /
                                 duration_ms);
        }
        if (inserted_frame_count > 0) {
          fps_out->set_insertedfps(static_cast<double>(inserted_frame_count) *
                                   1000.0 / duration_ms);
        }
      }
    }
  }

  if (ring_latency_rows > 0) {
    last_sample_ts_ns_ = sample_ts_ns;
  }

  // 根据本次采样的帧耗时计算 jank / smooth / tp90_fps
  {
    const int n = fps_out->frames_size();
    if (n > 0) {
      std::vector<int64_t> durs;
      durs.reserve(static_cast<size_t>(n));
      int64_t sum_dur = 0;
      for (int i = 0; i < n; ++i) {
        int64_t d = fps_out->frames(i).duration();
        if (d > 0) {
          durs.push_back(d);
          sum_dur += d;
        }
      }
      if (!durs.empty()) {
        double avg_dur = static_cast<double>(sum_dur) / durs.size();
        double threshold_big = avg_dur * 1.5;
        double threshold_normal = avg_dur * 1.2;

        int big_jank = 0;
        int normal_jank = 0;
        int smooth_count = 0;
        for (int64_t d : durs) {
          double dd = static_cast<double>(d);
          if (dd >= threshold_big) {
            big_jank++;
          } else if (dd >= threshold_normal) {
            normal_jank++;
          }
          if (d < 40000000) {
            smooth_count++;
          }
        }

        fps_out->set_bigjank(big_jank);
        fps_out->set_normaljank(normal_jank);
        fps_out->set_smooth(
            static_cast<double>(smooth_count) / durs.size() * 100.0);

        std::vector<int64_t> sorted_durs = durs;
        std::sort(sorted_durs.begin(), sorted_durs.end());
        size_t p90_idx = static_cast<size_t>(sorted_durs.size() * 0.9);
        if (p90_idx >= sorted_durs.size())
          p90_idx = sorted_durs.size() - 1;
        fps_out->set_tp90fps(1e9 / static_cast<double>(sorted_durs[p90_idx]));
      }
    }
  }

  return has_data;
}

// --- FpsStat ---

FpsStat::FpsStat() = default;

FpsStat::~FpsStat() { bump_high_refresh_cancel_token(); }

void FpsStat::bump_high_refresh_cancel_token() {
  high_refresh_cancel_token_.fetch_add(1U, std::memory_order_relaxed);
}

void FpsStat::reset_state() {
  bump_high_refresh_cancel_token();
  vsync_period_ns_ = 0;
  surface_layers_.clear();
  activity_layers_.clear();
  latency_layer_.clear();
}

void FpsStat::reset() { reset_state(); }

void FpsStat::enable() {
  enabled_ = true;
  reset_state();
  time_delta_ = time_util::now_unix_ns() - time_util::monotonic_ns();
}

void FpsStat::disable() {
  bump_high_refresh_cancel_token();
  enabled_ = false;
}

std::string FpsStat::shell_single_quote(const std::string &s) {
  std::string r = "'";
  for (char c : s) {
    if (c == '\'') {
      r += "'\\''";
    } else {
      r += c;
    }
  }
  r += '\'';
  return r;
}

void FpsStat::preprocess_layer_name(std::string &line) {
  static const char k_prefix[] = "RequestedLayerState{";
  constexpr size_t k_plen = sizeof(k_prefix) - 1;
  if (line.size() < k_plen || line.compare(0, k_plen, k_prefix) != 0) {
    return;
  }
  const size_t i = k_plen;
  const size_t hash = line.find('#', i);
  if (hash == std::string::npos) {
    return;
  }
  size_t j = hash + 1;
  while (j < line.size() && line[j] >= '0' && line[j] <= '9') {
    ++j;
  }
  line = line.substr(i, j - i);
}

bool FpsStat::should_skip_layer_name(const std::string &layer) {
  static const char *k_skip[] = {"StatusBar", "NavigationBar",
                                 "NotificationShade", "InputMethod",
                                 "Wallpaper"};
  for (const char *s : k_skip) {
    if (layer.find(s) != std::string::npos) {
      return true;
    }
  }
  return false;
}

bool FpsStat::skip_to_refresh_period_line(FILE *fp, char *buf, size_t buf_size,
                                          uint32_t *period_out) {
  while (fgets(buf, static_cast<int>(buf_size), fp) != nullptr) {
    if (is_all_digit_line(buf)) {
      *period_out = static_cast<uint32_t>(std::strtoul(buf, nullptr, 10));
      return true;
    }
  }
  return false;
}

int FpsStat::try_single_layer(FpsLatencyCalculator &calc,
                              perfdeck::Performance &perf,
                              int64_t sample_ts_ns) {
  perf.mutable_fpsstat()->Clear();

  const std::string cmd = std::string("dumpsys SurfaceFlinger --latency ") +
                          shell_single_quote(calc.display_layer()) +
                          " 2>/dev/null";
  debug_log("fps: try_single_layer, cmd=%s", cmd.c_str());
  auto fp = util_popen(cmd.c_str(), "r");
  if (!fp) {
    error_log("fps: popen failed for latency");
    return -1;
  }
  char head[1024];
  uint32_t period = 0;
  if (!skip_to_refresh_period_line(fp.get(), head, sizeof(head), &period)) {
    debug_log("fps: no refresh period in latency dump");
    return -1;
  }
  calc.set_vsync_period_ns(period);
  if (!calc.parse_latency_dump(fp.get(), sample_ts_ns, time_delta_, perf)) {
    return -1;
  }
  vsync_period_ns_ = (vsync_period_ns_ == 0)
                         ? calc.vsync_period_ns()
                         : std::min(vsync_period_ns_, calc.vsync_period_ns());

  if (perf.fpsstat().fps() > 0) {
    return 1;
  }
  return 0;
}

int FpsStat::try_layers_vector(
    std::vector<std::shared_ptr<FpsLatencyCalculator>> &layers,
    perfdeck::Performance &perf, int64_t sample_ts_ns) {
  for (size_t i = 0; i < layers.size(); ++i) {
    if (!layers[i] || should_skip_layer_name(layers[i]->display_layer())) {
      continue;
    }
    const int r = try_single_layer(*layers[i], perf, sample_ts_ns);
    if (r == -1) {
      return -1;
    }
    if (r == 1) {
      latency_layer_ = layers[i]->display_layer();
      if (i != 0) {
        std::swap(layers[0], layers[i]);
      }
      return 1;
    }
  }
  return 0;
}

// - SurfaceView：行首为 SurfaceView 进 normal，否则进 abnormal；
// - Activity：包名在行首进 normal，否则进 abnormal；
// - 仅当出现过「非 SurfaceView 分支的、含包名」的 activity 行时
// has_activity=true 才替换列表，
//   否则保留原 surface_layers_/activity_layers_。
void FpsStat::collect_layers_for_app() {
  if (app_package_name_.empty()) {
    return;
  }

  std::vector<std::shared_ptr<FpsLatencyCalculator>> pool_s = surface_layers_;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> pool_a = activity_layers_;

  std::vector<std::shared_ptr<FpsLatencyCalculator>> normal_surface;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> abnormal_surface;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> normal_activity;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> abnormal_activity;

  bool has_activity = false;

  auto fp = util_popen("dumpsys SurfaceFlinger --list 2>/dev/null", "r");
  if (!fp) {
    return;
  }
  std::set<std::string> seen;
  char buf[4096];
  static constexpr char k_surface_view[] = "SurfaceView";
  constexpr size_t k_sv_len = sizeof(k_surface_view) - 1;

  while (fgets(buf, sizeof(buf), fp.get()) != nullptr) {
    if (buf[0] == '\n') {
      continue;
    }
    size_t len = std::strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
      buf[--len] = '\0';
    }
    if (len == 0) {
      continue;
    }
    std::string line(buf);
    if (line.find(":Inset") != std::string::npos ||
        line.find("Background for") != std::string::npos) {
      continue;
    }
    preprocess_layer_name(line);
    if (!seen.insert(line).second) {
      continue;
    }

    const size_t svpos = line.find(k_surface_view);
    if (svpos != std::string::npos) {
      const size_t after_sv = svpos + k_sv_len;
      if (after_sv < line.size() &&
          line.find(app_package_name_, after_sv) == std::string::npos) {
        continue;
      }
      auto c = take_from_pool(pool_s, line);
      if (!c) {
        c = std::make_shared<FpsLatencyCalculator>(line);
      }
      if (svpos == 0) {
        normal_surface.push_back(std::move(c));
      } else {
        abnormal_surface.push_back(std::move(c));
      }
      continue;
    }

    const size_t actpos = line.find(app_package_name_);
    if (actpos != std::string::npos) {
      has_activity = true;
      auto c = take_from_pool(pool_a, line);
      if (!c) {
        c = std::make_shared<FpsLatencyCalculator>(line);
      }
      if (actpos == 0) {
        normal_activity.push_back(std::move(c));
      } else {
        abnormal_activity.push_back(std::move(c));
      }
    }
  }

  if (!has_activity) {
    debug_log("fps: no fit LatencyArgs (package=%s)",
              app_package_name_.c_str());
    return;
  }

  if (normal_surface.empty() && !abnormal_surface.empty()) {
    normal_surface.swap(abnormal_surface);
  }
  if (normal_activity.empty() && !abnormal_activity.empty()) {
    normal_activity.swap(abnormal_activity);
  }

  surface_layers_ = std::move(normal_surface);
  activity_layers_ = std::move(normal_activity);
  latency_layer_.clear();
}

FpsLatencyCalculator *
FpsStat::find_calculator(const std::string &display_layer) {
  for (auto &p : surface_layers_) {
    if (p && p->display_layer() == display_layer) {
      return p.get();
    }
  }
  for (auto &p : activity_layers_) {
    if (p && p->display_layer() == display_layer) {
      return p.get();
    }
  }
  return nullptr;
}

void FpsStat::set_app_package_name(const std::string &package_name) {
  app_package_name_ = package_name;
  surface_layers_.clear();
  activity_layers_.clear();
  latency_layer_.clear();
  vsync_period_ns_ = 0;
}

void FpsStat::set_time_delta(int64_t time_delta) { time_delta_ = time_delta; }

void FpsStat::update(perfdeck::Performance &perf) {
  std::lock_guard<std::mutex> lock(stat_mutex_);
  if (!enabled_) {
    return;
  }
  // 设备息屏/唤醒后，monotonic 与 unix 的偏移可能变化；每次采样前刷新可避免
  // latency(vsync monotonic) 转 wall time 的长期漂移。
  time_delta_ = time_util::now_unix_ns() - time_util::monotonic_ns();
  const int64_t sample_ts_ns = perf.timestamp();
  perf.mutable_fpsstat()->Clear();

  if (surface_layers_.empty() && activity_layers_.empty()) {
    collect_layers_for_app();
    if (surface_layers_.empty() && activity_layers_.empty()) {
      return;
    }
  }

  int surfaceview_res = 0;
  if (!surface_layers_.empty()) {
    surfaceview_res = try_layers_vector(surface_layers_, perf, sample_ts_ns);
    if (surfaceview_res == -1) {
      surface_layers_.clear();
      activity_layers_.clear();
      latency_layer_.clear();
      return;
    }
  }

  if (surfaceview_res == 0 && !activity_layers_.empty()) {
    const int act_res = try_layers_vector(activity_layers_, perf, sample_ts_ns);
    if (act_res == -1) {
      surface_layers_.clear();
      activity_layers_.clear();
      latency_layer_.clear();
      return;
    }
  }

  if (surface_layers_.empty() || surfaceview_res == 0) {
    collect_layers_for_app();
  }

  const bool got_fps = perf.fpsstat().fps() > 0;
  const std::string hr_layer = latency_layer_;
  const uint32_t hr_period = vsync_period_ns_;

  if (latency_layer_.empty()) {
    debug_log("fps: no layer for package=%s", app_package_name_.c_str());
  }

  if (got_fps && !hr_layer.empty() && hr_period > 0 &&
      hr_period < k100hzPeriodNs) {
    debug_log("fps: high refresh extra sample scheduled (period_ns=%u)",
              static_cast<unsigned>(hr_period));
    schedule_high_refresh_extra_sample(hr_layer);
  }
}

void FpsStat::schedule_high_refresh_extra_sample(const std::string &layer) {
  const uint64_t token =
      high_refresh_cancel_token_.load(std::memory_order_relaxed);
  std::thread([this, layer, token]() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    if (high_refresh_cancel_token_.load(std::memory_order_relaxed) != token) {
      return;
    }
    std::lock_guard<std::mutex> lock(stat_mutex_);
    if (!enabled_) {
      return;
    }
    if (high_refresh_cancel_token_.load(std::memory_order_relaxed) != token) {
      return;
    }
    high_refresh_extra_sample(layer);
  }).detach();
}

void FpsStat::high_refresh_extra_sample(const std::string &layer) {
  perfdeck::Performance scratch;

  FpsLatencyCalculator *calc = find_calculator(layer);
  if (calc == nullptr) {
    debug_log("fps: high_refresh_extra_sample, layer not in pool: %s",
              layer.c_str());
    return;
  }

  scratch.mutable_fpsstat()->Clear();

  const std::string cmd = std::string("dumpsys SurfaceFlinger --latency ") +
                          shell_single_quote(layer) + " 2>/dev/null";
  auto fp = util_popen(cmd.c_str(), "r");
  if (!fp) {
    return;
  }
  char head[1024];
  uint32_t period = 0;
  if (!skip_to_refresh_period_line(fp.get(), head, sizeof(head), &period)) {
    return;
  }
  calc->set_vsync_period_ns(period);
  const int64_t sample_ts_ns = time_util::now_unix_ns();
  time_delta_ = sample_ts_ns - time_util::monotonic_ns();
  if (calc->parse_latency_dump(fp.get(), sample_ts_ns, time_delta_, scratch)) {
    const perfdeck::FpsStat &fs = scratch.fpsstat();
    if (fs.frames_size() > 0) {
      calc->set_pending_extra_frames_from(fs);
    }
  }
}
