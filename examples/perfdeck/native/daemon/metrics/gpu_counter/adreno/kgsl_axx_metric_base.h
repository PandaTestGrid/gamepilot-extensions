#ifndef HAPPY_ANDROID_DAEMON_KGSL_AXX_METRIC_BASE_H
#define HAPPY_ANDROID_DAEMON_KGSL_AXX_METRIC_BASE_H

#include <cstdint>
#include <string>
#include <vector>

class AdrenoCounterRegistry;

struct AdrenoCounterDescriptor {
  std::string group_name;
  uint32_t countable = 0;
};

class AdrenoMetricBase {
public:
  AdrenoMetricBase(const std::string &name, const std::string &description,
                   const std::string &unit, int device_id,
                   double max_frequency);
  virtual ~AdrenoMetricBase() = default;

  const std::string &name() const;
  const std::string &description() const;
  const std::string &unit() const;
  const std::vector<AdrenoCounterDescriptor> &required_counters() const;
  void set_counter_registry(const AdrenoCounterRegistry *counter_registry);

  virtual bool get_computed_value(double &value, double timespan) = 0;

protected:
  bool read_countable(const std::string &group_name, uint32_t countable,
                      double &value) const;
  bool read_countable_only_for_lopc(const std::string &group_name,
                                    uint32_t countable, double &value) const;

  double percent(double value) const;
  virtual double numTexturePipes() const;
  virtual double numShaderPipes() const;
  virtual double numAluPerShaderPipe() const;
  double numEfuBlocksPerShaderPipe() const;

  void add_required_countable(const std::string &group_name,
                              uint32_t countable);
  void add_required_countable_only_for_lopc(const std::string &group_name,
                                            uint32_t countable);

  const int device_id_;
  const double max_frequency_;
  const bool is_lopc_ = false;
  const AdrenoCounterRegistry *counter_registry_ = nullptr;
  std::vector<AdrenoCounterDescriptor> required_counters_;

private:
  const std::string name_;
  const std::string description_;
  const std::string unit_;
};

class A6xMetric : public AdrenoMetricBase {
public:
  using AdrenoMetricBase::AdrenoMetricBase;
  using AdrenoMetricBase::read_countable;
  double numTexturePipes() const override;
  double numShaderPipes() const override;
  double numAluPerShaderPipe() const override;

protected:
  using AdrenoMetricBase::add_required_countable;
  void add_required_countable(uint32_t type);
  bool read_countable(uint32_t type, double &value) const;
};

class A7vMetric : public AdrenoMetricBase {
public:
  using AdrenoMetricBase::AdrenoMetricBase;
  double numTexturePipes() const override;
  double numShaderPipes() const override;
  double numAluPerShaderPipe() const override;
};

class A7xMetric : public AdrenoMetricBase {
public:
  using AdrenoMetricBase::AdrenoMetricBase;
  using AdrenoMetricBase::read_countable;
  double numTexturePipes() const override;
  double numShaderPipes() const override;
  double numAluPerShaderPipe() const override;

protected:
  using AdrenoMetricBase::add_required_countable;
  void add_required_countable(uint32_t type);
  bool read_countable(uint32_t type, double &value) const;
};

class A8xMetric : public AdrenoMetricBase {
public:
  using AdrenoMetricBase::AdrenoMetricBase;
  using AdrenoMetricBase::read_countable;
  double numTexturePipes() const override;
  double numShaderPipes() const override;
  double numAluPerShaderPipe() const override;

protected:
  using AdrenoMetricBase::add_required_countable;
  using AdrenoMetricBase::add_required_countable_only_for_lopc;
  void add_required_countable(uint32_t type);
  bool read_countable(uint32_t type, double &value) const;
};

#endif // HAPPY_ANDROID_DAEMON_KGSL_AXX_METRIC_BASE_H
