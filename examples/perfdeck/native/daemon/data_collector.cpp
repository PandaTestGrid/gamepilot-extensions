#include "data_collector.h"
#include "log.h"
#include "time_util.h"

DataCollector::DataCollector() { start_workers(); }

DataCollector::~DataCollector() { stop_workers(); }

DataCollector::MetricWorker *
DataCollector::worker_for(perfdeck::MetricType metric_type) {
  switch (metric_type) {
  case perfdeck::POWER:
    return &worker_power_;
  case perfdeck::GPU_COUNTER:
    return &worker_gpu_;
  case perfdeck::SCREENSHOT:
    return &worker_screenshot_;
  case perfdeck::FPS:
    return &worker_fps_;
  case perfdeck::GPU_FREQUENCY:
    return &worker_gpu_freq_;
  case perfdeck::TEMPERATURE:
    return &worker_temperature_;
  case perfdeck::GPU_UTILIZATION:
    return &worker_gpu_utilization_;
  case perfdeck::MEMORY:
    return &worker_memory_;
  case perfdeck::CPU_USAGE:
    return &worker_cpu_usage_;
  case perfdeck::FRAME_POWER:
  default:
    return nullptr;
  }
}

void DataCollector::worker_loop(perfdeck::MetricType metric_type,
                                MetricWorker *worker) {
  for (;;) {
    int64_t tick_ts = 0;
    std::function<void(const perfdeck::Performance &)> send_performance;
    {
      std::unique_lock<std::mutex> lock(worker->mu);
      worker->cv.wait(lock,
                      [worker]() { return worker->stop || worker->has_job; });
      if (worker->stop && !worker->has_job) {
        return;
      }
      tick_ts = worker->tick_ts;
      send_performance = std::move(worker->send_performance);
      // has_job 保持为 true，直到本拍采集/发送结束，期间新投递会 skip
    }

    perfdeck::Performance perf;
    collect_metric(metric_type, tick_ts, perf);
    dispatch_derived_metrics_if_needed(metric_type, perf, send_performance);
    if (send_performance) {
      send_performance(perf);
    }

    {
      std::lock_guard<std::mutex> lock(worker->mu);
      worker->has_job = false;
      if (worker->stop) {
        return;
      }
    }
  }
}

void DataCollector::start_workers() {
  const perfdeck::MetricType types[] = {
      perfdeck::POWER,         perfdeck::GPU_COUNTER,
      perfdeck::SCREENSHOT,    perfdeck::FPS,
      perfdeck::GPU_FREQUENCY, perfdeck::TEMPERATURE,
      perfdeck::GPU_UTILIZATION, perfdeck::MEMORY, perfdeck::CPU_USAGE,
  };
  for (const perfdeck::MetricType metric_type : types) {
    MetricWorker *worker = worker_for(metric_type);
    if (worker == nullptr || worker->thread.joinable()) {
      continue;
    }
    worker->thread = std::thread([this, metric_type, worker]() {
      worker_loop(metric_type, worker);
    });
  }
}

void DataCollector::stop_workers() {
  const perfdeck::MetricType types[] = {
      perfdeck::POWER,         perfdeck::GPU_COUNTER,
      perfdeck::SCREENSHOT,    perfdeck::FPS,
      perfdeck::GPU_FREQUENCY, perfdeck::TEMPERATURE,
      perfdeck::GPU_UTILIZATION, perfdeck::MEMORY, perfdeck::CPU_USAGE,
  };
  for (const perfdeck::MetricType metric_type : types) {
    MetricWorker *worker = worker_for(metric_type);
    if (worker == nullptr) {
      continue;
    }
    {
      std::lock_guard<std::mutex> lock(worker->mu);
      worker->stop = true;
      worker->has_job = false;
      worker->send_performance = nullptr;
    }
    worker->cv.notify_all();
  }
  for (const perfdeck::MetricType metric_type : types) {
    MetricWorker *worker = worker_for(metric_type);
    if (worker != nullptr && worker->thread.joinable()) {
      worker->thread.join();
    }
  }
}

bool DataCollector::is_metric_enabled(perfdeck::MetricType metric_type) const {
  return enabled_types_.count(metric_type) != 0U;
}

void DataCollector::sync_gpu_counter_state() {
  if (enabled_gpu_metrics_.empty()) {
    gpu_counter_stat_.reset();
    return;
  }
  if (!gpu_counter_stat_) {
    gpu_counter_stat_ = std::make_unique<GpuCounterStat>();
    for (const auto &p : enabled_gpu_metrics_) {
      gpu_counter_stat_->apply_gpu_metric(true, p.first, p.second);
    }
  }
  if (is_metric_enabled(perfdeck::GPU_COUNTER)) {
    gpu_counter_stat_->enable();
  } else {
    gpu_counter_stat_->disable();
  }
}

void DataCollector::apply_enable_metric(bool enable,
                                        perfdeck::MetricType metric_type) {
  if (enable) {
    if (!enabled_types_.insert(metric_type).second) {
      return;
    }
  } else {
    if (enabled_types_.erase(metric_type) == 0) {
      return;
    }
  }
  switch (metric_type) {
  case perfdeck::FRAME_POWER:
    if (enable) {
      if (!frame_power_stat_) {
        frame_power_stat_ = std::make_unique<FramePowerStat>();
      }
      frame_power_stat_->enable();
    } else {
      frame_power_stat_.reset();
    }
    break;
  case perfdeck::POWER:
    if (enable) {
      if (!power_stat_) {
        power_stat_ = std::make_unique<PowerStat>();
      }
      power_stat_->enable();
    } else {
      power_stat_.reset();
    }
    break;
  case perfdeck::GPU_COUNTER:
    sync_gpu_counter_state();
    break;
  case perfdeck::SCREENSHOT:
    if (enable) {
      if (!screenshot_stat_) {
        screenshot_stat_ = std::make_unique<Screenshot>();
      }
      sync_screenshot_state();
      screenshot_stat_->enable();
    } else {
      screenshot_stat_.reset();
    }
    break;
  case perfdeck::FPS:
    if (enable) {
      if (!fps_stat_) {
        fps_stat_ = std::make_unique<FpsStat>();
      }
      fps_stat_->enable();
      fps_stat_->set_app_package_name(app_package_name_);
    } else {
      fps_stat_.reset();
    }
    break;
  case perfdeck::GPU_FREQUENCY:
    if (enable) {
      if (!gpu_freq_stat_) {
        gpu_freq_stat_ = std::make_unique<GpuFreqStat>();
      }
      gpu_freq_stat_->enable();
    } else {
      gpu_freq_stat_.reset();
    }
    break;
  case perfdeck::TEMPERATURE:
    if (enable) {
      if (!temperature_stat_) {
        temperature_stat_ = std::make_unique<TemperatureStat>();
      }
      temperature_stat_->enable();
    } else {
      temperature_stat_.reset();
    }
    break;
  case perfdeck::GPU_UTILIZATION:
    if (enable) {
      if (!gpu_utilization_stat_) {
        gpu_utilization_stat_ = std::make_unique<GpuUtilizationStat>();
      }
      gpu_utilization_stat_->enable();
    } else {
      gpu_utilization_stat_.reset();
    }
    break;
  case perfdeck::MEMORY:
    if (enable) {
      if (!memory_stat_) {
        memory_stat_ = std::make_unique<MemoryStat>();
      }
      memory_stat_->enable();
      if (!app_package_name_.empty()) {
        memory_stat_->set_package_name(app_package_name_);
      }
    } else {
      memory_stat_.reset();
    }
    break;
  case perfdeck::CPU_USAGE:
    if (enable) {
      if (!cpu_stat_) {
        cpu_stat_ = std::make_unique<CpuStat>();
      }
      cpu_stat_->enable();
      if (!app_package_name_.empty()) {
        cpu_stat_->set_package_name(app_package_name_);
      }
    } else {
      cpu_stat_.reset();
    }
    break;
  default:
    break;
  }
}

void DataCollector::apply_enable_gpu_metric(bool enable, int32_t group_id,
                                            int32_t metric_id) {
  const auto key = std::make_pair(group_id, metric_id);
  if (enable) {
    enabled_gpu_metrics_.insert(key);
  } else {
    enabled_gpu_metrics_.erase(key);
  }

  if (enabled_gpu_metrics_.empty()) {
    gpu_counter_stat_.reset();
    return;
  }

  if (!gpu_counter_stat_) {
    gpu_counter_stat_ = std::make_unique<GpuCounterStat>();
    for (const auto &p : enabled_gpu_metrics_) {
      gpu_counter_stat_->apply_gpu_metric(true, p.first, p.second);
    }
    if (is_metric_enabled(perfdeck::GPU_COUNTER)) {
      gpu_counter_stat_->enable();
    } else {
      gpu_counter_stat_->disable();
    }
    return;
  }

  gpu_counter_stat_->apply_gpu_metric(enable, group_id, metric_id);
}

void DataCollector::sync_screenshot_state() {
  if (!screenshot_stat_) {
    return;
  }
  const int32_t iv = screenshot_interval_ < 1 ? 1 : screenshot_interval_;
  screenshot_stat_->set_capture_interval(static_cast<uint32_t>(iv));
}

void DataCollector::set_screenshot_interval(int32_t interval) {
  screenshot_interval_ = interval < 1 ? 1 : interval;
  sync_screenshot_state();
}

void DataCollector::set_app_package_name(const std::string &package_name) {
  app_package_name_ = package_name;
  if (fps_stat_) {
    fps_stat_->set_app_package_name(package_name);
  }
  if (memory_stat_) {
    memory_stat_->set_package_name(package_name);
  }
  if (cpu_stat_) {
    cpu_stat_->set_package_name(package_name);
  }
}

void DataCollector::on_start_test() {
  sync_gpu_counter_state();
  if (screenshot_stat_) {
    screenshot_stat_->reset();
  }
  if (fps_stat_) {
    fps_stat_->reset();
  }
  if (frame_power_stat_) {
    frame_power_stat_->reset();
  }
  if (cpu_stat_) {
    cpu_stat_->enable();
  }
}

void DataCollector::on_stop_test() {
  if (gpu_counter_stat_) {
    gpu_counter_stat_->reset();
  }
  if (screenshot_stat_) {
    screenshot_stat_->reset();
  }
  if (fps_stat_) {
    fps_stat_->reset();
  }
  if (frame_power_stat_) {
    frame_power_stat_->reset();
  }
}

int64_t DataCollector::unix_timestamp_ns() { return time_util::now_unix_ns(); }

void DataCollector::collect_metric(perfdeck::MetricType metric_type,
                                   int64_t timestamp_unix_ns,
                                   perfdeck::Performance &perf) {
  perf.Clear();
  perf.set_timestamp(timestamp_unix_ns);
  switch (metric_type) {
  case perfdeck::POWER:
    if (power_stat_) {
      power_stat_->update(perf);
    }
    break;
  case perfdeck::GPU_COUNTER:
    if (gpu_counter_stat_) {
      gpu_counter_stat_->update(perf);
    }
    break;
  case perfdeck::SCREENSHOT:
    if (screenshot_stat_) {
      screenshot_stat_->update(perf);
    }
    break;
  case perfdeck::FPS:
    if (fps_stat_) {
      fps_stat_->update(perf);
    }
    break;
  case perfdeck::FRAME_POWER:
    break;
  case perfdeck::GPU_FREQUENCY:
    if (gpu_freq_stat_) {
      gpu_freq_stat_->update(perf);
    }
    break;
  case perfdeck::TEMPERATURE:
    if (temperature_stat_) {
      temperature_stat_->update(perf);
    }
    break;
  case perfdeck::GPU_UTILIZATION:
    if (gpu_utilization_stat_) {
      gpu_utilization_stat_->update(perf);
    }
    break;
  case perfdeck::MEMORY:
    if (memory_stat_) {
      memory_stat_->update(perf);
    }
    break;
  case perfdeck::CPU_USAGE:
    if (cpu_stat_) {
      cpu_stat_->update(perf);
    }
    break;
  default:
    break;
  }
}

void DataCollector::dispatch_derived_metrics_if_needed(
    perfdeck::MetricType metric_type, const perfdeck::Performance &perf,
    const std::function<void(const perfdeck::Performance &)>
        &send_performance) {
  // Frame Power 由 FPS 和 POWER 驱动采集，不单独异步采集
  if (!frame_power_stat_ || !is_metric_enabled(perfdeck::FRAME_POWER) ||
      !is_metric_enabled(perfdeck::FPS) ||
      !is_metric_enabled(perfdeck::POWER)) {
    return;
  }
  if (metric_type == perfdeck::FPS) {
    frame_power_stat_->on_fps_sample(perf, send_performance);
  } else if (metric_type == perfdeck::POWER) {
    frame_power_stat_->on_power_sample(perf, send_performance);
  }
}

void DataCollector::collect_and_dispatch_async(
    std::function<void(const perfdeck::Performance &)> send_performance) {
  const int64_t tick_ts = unix_timestamp_ns();
  for (const perfdeck::MetricType metric_type : enabled_types_) {
    collect_and_dispatch_impl(tick_ts, metric_type, send_performance);
  }
}

void DataCollector::collect_and_dispatch_async_without_gpu(
    std::function<void(const perfdeck::Performance &)> send_performance) {
  const int64_t tick_ts = unix_timestamp_ns();
  for (const perfdeck::MetricType metric_type : enabled_types_) {
    // POWER 由独立线程按可配置间隔采集，避免跟着这条 1 秒节拍走。
    if (metric_type == perfdeck::GPU_COUNTER ||
        metric_type == perfdeck::POWER) {
      continue;
    }
    collect_and_dispatch_impl(tick_ts, metric_type, send_performance);
  }
}

void DataCollector::collect_and_dispatch_metric_async(
    perfdeck::MetricType metric_type,
    std::function<void(const perfdeck::Performance &)> send_performance) {
  collect_and_dispatch_impl(unix_timestamp_ns(), metric_type, send_performance);
}

void DataCollector::collect_and_dispatch_impl(
    const int64_t tick_ts, perfdeck::MetricType metric_type,
    const std::function<void(const perfdeck::Performance &)>
        &send_performance) {
  MetricWorker *worker = worker_for(metric_type);
  if (worker == nullptr) {
    // FRAME_POWER 等由其他指标驱动，不单独异步采集
    return;
  }

  {
    std::lock_guard<std::mutex> lock(worker->mu);
    if (worker->stop) {
      return;
    }
    if (worker->has_job) {
      debug_log("metric async skipped (still busy): type=%d",
                static_cast<int>(metric_type));
      return;
    }
    worker->tick_ts = tick_ts;
    worker->send_performance = send_performance;
    worker->has_job = true;
  }
  worker->cv.notify_one();
}

bool DataCollector::get_gpu_counter_info(perfdeck::GetGpuCounterInfoRsp &rsp) {
  rsp.Clear();
  if (gpu_counter_stat_) {
    return gpu_counter_stat_->get_group_infos(rsp);
  }
  GpuCounterStat temp;
  return temp.get_group_infos(rsp);
}
