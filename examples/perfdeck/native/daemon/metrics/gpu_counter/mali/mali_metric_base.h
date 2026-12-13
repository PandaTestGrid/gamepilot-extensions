#ifndef HAPPY_ANDROID_DAEMON_MALI_METRIC_BASE_H
#define HAPPY_ANDROID_DAEMON_MALI_METRIC_BASE_H

#include <hwcpipe/hwcpipe_counter.h>
#include <hwcpipe/sampler.hpp>

#include <memory>
#include <string>
#include <vector>

class MaliHwcpipeReader {
public:
  explicit MaliHwcpipeReader(const hwcpipe::sampler<> *sampler);

  bool read_counter(hwcpipe_counter c, double &out) const;

private:
  const hwcpipe::sampler<> *sampler_ = nullptr;
};

class MaliMetricBase {
public:
  MaliMetricBase(std::string name, std::string description, std::string unit);
  virtual ~MaliMetricBase() = default;

  const std::string &name() const;
  const std::string &description() const;
  const std::string &unit() const;

  void set_reader(const MaliHwcpipeReader *reader);

  virtual bool get_computed_value(double &value, double timespan) = 0;

protected:
  bool read_counter(hwcpipe_counter c, double &out) const;

  std::string name_;
  std::string description_;
  std::string unit_;
  const MaliHwcpipeReader *reader_ = nullptr;
};

class MaliMetricsLabel {
public:
  MaliMetricsLabel(std::string label_name, std::string label_description);
  MaliMetricsLabel(const MaliMetricsLabel &) = delete;
  MaliMetricsLabel &operator=(const MaliMetricsLabel &) = delete;
  MaliMetricsLabel(MaliMetricsLabel &&) = default;
  MaliMetricsLabel &operator=(MaliMetricsLabel &&) = delete;

  void add_metric(std::unique_ptr<MaliMetricBase> metric);
  const std::string &label_name() const { return name_; }
  const std::string &label_description() const { return description_; }
  std::vector<std::unique_ptr<MaliMetricBase>> &label_metrics() {
    return metrics_;
  }
  const std::vector<std::unique_ptr<MaliMetricBase>> &label_metrics() const {
    return metrics_;
  }

private:
  std::string name_;
  std::string description_;
  std::vector<std::unique_ptr<MaliMetricBase>> metrics_;
};

class GxxBase {
public:
  explicit GxxBase();
  virtual ~GxxBase() = default;

  GxxBase(const GxxBase &) = delete;
  GxxBase &operator=(const GxxBase &) = delete;

  const std::vector<MaliMetricsLabel> &metric_groups() const;

protected:
  std::vector<MaliMetricsLabel> labels_;
};

#endif // HAPPY_ANDROID_DAEMON_MALI_METRIC_BASE_H
