#ifndef HAPPY_ANDROID_DAEMON_KGSL_METRICS_H
#define HAPPY_ANDROID_DAEMON_KGSL_METRICS_H

#include "kgsl_axx_metrics.h"
#include "kgsl_util.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

class AdrenoMetricsLabel {
public:
  AdrenoMetricsLabel(const std::string &name, const std::string &description) : name(name), description(description) {}
  AdrenoMetricsLabel(const AdrenoMetricsLabel &) = delete;
  AdrenoMetricsLabel &operator=(const AdrenoMetricsLabel &) = delete;
  AdrenoMetricsLabel(AdrenoMetricsLabel &&other) noexcept
      : name(std::move(other.name)), description(std::move(other.description)),
        metrics(std::move(other.metrics)) {}
  AdrenoMetricsLabel &operator=(AdrenoMetricsLabel &&) = delete;
  void add_metric(std::unique_ptr<AdrenoMetricBase> metric) { metrics.push_back(std::move(metric)); }
  const std::string &label_name() const { return name; }
  const std::string &label_description() const { return description; }
  const std::vector<std::unique_ptr<AdrenoMetricBase>> &label_metrics() const {
    return metrics;
  }

private:
  const std::string name;
  const std::string description;
  std::vector<std::unique_ptr<AdrenoMetricBase>> metrics;
};

class AxxBase {
public:
  explicit AxxBase(int device_id, double gpu_max_frequency);
  virtual ~AxxBase() = default;

  AxxBase(const AxxBase &) = delete;
  AxxBase &operator=(const AxxBase &) = delete;

  int device_id() const;
  AdrenoFamily family() const;
  double gpu_max_frequency() const;

  const std::vector<AdrenoMetricsLabel> &metric_groups() const;

protected:
  int device_id_ = 0;
  double gpu_max_frequency_ = 0.0;
  std::vector<AdrenoMetricsLabel> labels_;
};

class A6xMetrics : public AxxBase {
public:
  explicit A6xMetrics(int device_id, double gpu_max_frequency);
};

class A7vMetrics : public AxxBase {
public:
  explicit A7vMetrics(int device_id, double gpu_max_frequency);
};

class A7xMetrics : public AxxBase {
public:
  explicit A7xMetrics(int device_id, double gpu_max_frequency);
};

class A8xMetrics : public AxxBase {
public:
  explicit A8xMetrics(int device_id, double gpu_max_frequency);
};

class AdrenoMetricsFactory {
public:
  static std::unique_ptr<AxxBase> create(AdrenoFamily family, int device_id,
                                         double gpu_max_frequency);
  static std::unique_ptr<AxxBase>
  create_by_device_name(const std::string &name, double gpu_max_frequency);
};

#endif // HAPPY_ANDROID_DAEMON_KGSL_METRICS_H
