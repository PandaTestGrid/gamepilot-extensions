#include "mali_metric_base.h"

#include <hwcpipe/sampler.hpp>

#include <cmath>
#include <system_error>

MaliHwcpipeReader::MaliHwcpipeReader(const hwcpipe::sampler<> *sampler)
    : sampler_(sampler) {}

bool MaliHwcpipeReader::read_counter(hwcpipe_counter c, double &out) const {
  if (sampler_ == nullptr) {
    return false;
  }
  hwcpipe::counter_sample sample;
  std::error_code ec = sampler_->get_counter_value(c, sample);
  if (ec) {
    return false;
  }
  switch (sample.type) {
  case hwcpipe::counter_sample::type::uint64:
    out = static_cast<double>(sample.value.uint64);
    break;
  case hwcpipe::counter_sample::type::float64:
    out = sample.value.float64;
    break;
  default:
    return false;
  }
  return std::isfinite(out);
}

MaliMetricBase::MaliMetricBase(std::string name, std::string description,
                               std::string unit)
    : name_(std::move(name)), description_(std::move(description)),
      unit_(std::move(unit)) {}

const std::string &MaliMetricBase::name() const { return name_; }

const std::string &MaliMetricBase::description() const { return description_; }

const std::string &MaliMetricBase::unit() const { return unit_; }

void MaliMetricBase::set_reader(const MaliHwcpipeReader *reader) {
  reader_ = reader;
}

bool MaliMetricBase::read_counter(hwcpipe_counter c, double &out) const {
  if (reader_ == nullptr) {
    return false;
  }
  return reader_->read_counter(c, out);
}

MaliMetricsLabel::MaliMetricsLabel(std::string label_name,
                                   std::string label_description)
    : name_(std::move(label_name)), description_(std::move(label_description)) {
}

void MaliMetricsLabel::add_metric(std::unique_ptr<MaliMetricBase> metric) {
  metrics_.push_back(std::move(metric));
}

GxxBase::GxxBase() = default;

const std::vector<MaliMetricsLabel> &GxxBase::metric_groups() const {
  return labels_;
}