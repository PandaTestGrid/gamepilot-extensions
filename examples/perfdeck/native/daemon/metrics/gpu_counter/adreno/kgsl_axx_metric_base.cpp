#include "kgsl_axx_metric_base.h"

#include "adreno_counter_registry.h"
#include "adreno_custom_countable_factory.h"

namespace {

template <typename CountableInfoT>
bool sum_countables(const AdrenoCounterRegistry *counter_registry,
                    const std::vector<CountableInfoT> &countables,
                    double &value) {
  value = 0.0;
  if (counter_registry == nullptr) {
    return false;
  }

  for (const auto &counter : countables) {
    const uint64_t delta =
        counter_registry->delta_value(counter.group_name, counter.countable);
    if (delta == ~0ULL) {
      return false;
    }
    value += static_cast<double>(delta);
  }
  return true;
}

template <typename Factory, typename Type>
bool read_countable_impl(const AdrenoCounterRegistry *counter_registry,
                         Factory &factory, int device_id, Type type,
                         double &value) {
  factory.populate_countables(device_id);
  auto *countable = factory.get_countable_instance(type);
  if (countable == nullptr) {
    return false;
  }
  return sum_countables(counter_registry, countable->countables(), value);
}

} // namespace

AdrenoMetricBase::AdrenoMetricBase(const std::string &name,
                                   const std::string &description,
                                   const std::string &unit, int device_id,
                                   double max_frequency)
    : name_(name), description_(description), unit_(unit),
      device_id_(device_id), max_frequency_(max_frequency) {}

const std::string &AdrenoMetricBase::name() const { return name_; }

const std::string &AdrenoMetricBase::description() const {
  return description_;
}

const std::string &AdrenoMetricBase::unit() const { return unit_; }

const std::vector<AdrenoCounterDescriptor> &
AdrenoMetricBase::required_counters() const {
  return required_counters_;
}

void AdrenoMetricBase::set_counter_registry(
    const AdrenoCounterRegistry *counter_registry) {
  counter_registry_ = counter_registry;
}

bool AdrenoMetricBase::read_countable(const std::string &group_name,
                                      uint32_t countable, double &value) const {
  value = 0.0;
  if (counter_registry_ == nullptr) {
    return false;
  }

  const uint64_t delta = counter_registry_->delta_value(group_name, countable);
  if (delta == ~0ULL) {
    return false;
  }

  value = static_cast<double>(delta);
  return true;
}

// todo：lopc 含义未知
bool AdrenoMetricBase::read_countable_only_for_lopc(
    const std::string &group_name, uint32_t countable, double &value) const {
  if (counter_registry_ == nullptr) {
    return false;
  }
  value = 0.0;
  if (is_lopc_) {
    const uint64_t delta =
        counter_registry_->delta_value(group_name, countable);
    if (delta == ~0ULL) {
      return false;
    }
    value = static_cast<double>(delta);
  }
  return true;
}

double AdrenoMetricBase::percent(double value) const {
  double result = value * 100.0;
  if (result >= 103.0)
    return 0.0; // 数据异常，返回0
  if (result > 100.0 && result < 103.0)
    return 100.0;
  return result;
}

double AdrenoMetricBase::numTexturePipes() const {
  // 未知架构默认值，A6x/A7x/A8x 由派生类覆写。
  return 1.0;
}

double AdrenoMetricBase::numShaderPipes() const {
  // 未知架构默认值，A6x/A7x/A8x 由派生类覆写。
  return 1.0;
}

double A6xMetric::numShaderPipes() const {
  double result;

  if (device_id_ == 18) {
    return 6.0;
  }
  if ((unsigned int)device_id_ > 0x12) {
    if ((unsigned int)device_id_ > 0x1B) {
      result = 4.0;
      if (device_id_ != 28) {
        result = 0.0;
        if (device_id_ == 29) {
          return 16.0;
        }
      }
    } else {
      result = 4.0;
      if ((unsigned int)device_id_ >= 0x15) {
        return 6.0;
      }
    }
  } else if (device_id_ == 16) {
    return 4.0;
  } else {
    result = 2.0;
    if (device_id_ != 17 && (unsigned int)device_id_ <= 0xA) {
      result = 0.0;
      if (device_id_ != 0) {
        return 1.0;
      }
    }
  }
  return result;
}

double A6xMetric::numTexturePipes() const {
  double shader_pipes = numShaderPipes();

  if (device_id_ == 18) {
    return shader_pipes;
  }
  if ((unsigned int)device_id_ > 0x12) {
    if ((unsigned int)device_id_ <= 0x1B) {
      if ((unsigned int)device_id_ > 0x14) {
        return shader_pipes;
      }
      return shader_pipes + shader_pipes;
    }
    if (device_id_ == 28) {
      return shader_pipes * 3.0;
    }
    if (device_id_ == 29) {
      return shader_pipes;
    }
  } else {
    if ((unsigned int)device_id_ <= 0xE) {
      if ((unsigned int)device_id_ > 0xA) {
        return shader_pipes;
      }
      if ((unsigned int)device_id_ <= 6) {
        if (device_id_ != 0) {
          return shader_pipes;
        }
        return 0.0;
      }
      return shader_pipes + shader_pipes;
    }
    switch (device_id_) {
    case 16:
      return shader_pipes;
    case 17:
      return shader_pipes * 3.0;
    case 15:
      return shader_pipes + shader_pipes;
    default:
      break;
    }
  }
  return 0.0;
}

double A7xMetric::numShaderPipes() const {
  double result;

  if ((unsigned int)device_id_ > 0x26) {
    result = 4.0;
    if ((unsigned int)device_id_ > 0x29) {
      result = 12.0;
      if ((unsigned int)(device_id_ - 42) >= 2) {
        return 1.0;
      }
    }
  } else if ((unsigned int)device_id_ > 0x24) {
    return 12.0;
  } else if (device_id_ == 36) {
    return 8.0;
  } else {
    result = 6.0;
    if ((unsigned int)device_id_ <= 0x20) {
      result = 2.0;
      if (device_id_ != 31) {
        result = 1.0;
        if (device_id_ == 32) {
          return 8.0;
        }
      }
    }
  }
  return result;
}

double A7xMetric::numTexturePipes() const {
  if ((unsigned int)(device_id_ - 31) > 0xC) {
    return 1.0;
  }
  return numShaderPipes();
}

double A7vMetric::numShaderPipes() const {
  return 1.0;
}

double A7vMetric::numTexturePipes() const { return 1.0; }

double A8xMetric::numShaderPipes() const {
  double result = 12.0;

  if ((unsigned int)device_id_ > 0x37) {
    if (device_id_ != 57) {
      result = 1.0;
      if ((device_id_ & 0xFFFFFFFD) == 56)
        return 16.0;
    }
  } else {
    if ((unsigned int)device_id_ <= 0x31) {
      result = 8.0;
      if ((unsigned int)device_id_ <= 0x2E) {
        result = 1.0;
        if ((unsigned int)device_id_ >= 0x2C)
          return 2.0;
      }
    }
  }
  return result;
}

double A8xMetric::numTexturePipes() const {
  if ((unsigned int)(device_id_ - 44) > 0xE) {
    return 1.0;
  }
  return numShaderPipes();
}

double AdrenoMetricBase::numAluPerShaderPipe() const {
  // 未知架构默认值，A6x/A7x/A8x 由派生类覆写。
  return 1.0;
}

double A6xMetric::numAluPerShaderPipe() const {
  double result = 0.0;
  if (device_id_ == 17)
    return 384.0;
  if ((unsigned int)device_id_ <= 0x11) {
    if (device_id_ == 15)
      return 256.0;
    if (device_id_ == 16)
      return 128.0;
    if ((unsigned int)device_id_ <= 6) {
      result = 0.0;
      if (device_id_)
        return 64.0;
    } else {
      result = 128.0;
      if (device_id_ == 15)
        return 0.0;
    }
    return result;
  }
  if (device_id_ == 28)
    return 384.0;
  if ((unsigned int)device_id_ <= 0x1C) {
    result = 128.0;
    if (device_id_ == 28)
      return 0.0;
  } else {
    result = 0.0;
    if (device_id_ == 29)
      return 128.0;
  }
  return result;
}

double A7xMetric::numAluPerShaderPipe() const {
  if ((unsigned int)(device_id_ - 31) >= 0xD) {
    return 1.0;
  }
  return 128.0;
}

double A7vMetric::numAluPerShaderPipe() const {
  return 1.0;
}

double A8xMetric::numAluPerShaderPipe() const {
  double result;

  if (device_id_ == 56) {
    return 192.0;
  }
  if ((unsigned int)device_id_ > 0x38) {
    result = 128.0;
    if ((unsigned int)(device_id_ - 57) >= 2) {
      return 0.0;
    }
  } else {
    result = 128.0;
    if ((unsigned int)(device_id_ - 44) >= 0xC) {
      return 0.0;
    }
  }
  return result;
}

double AdrenoMetricBase::numEfuBlocksPerShaderPipe() const {
  double result = 0.0;

  if ((unsigned int)device_id_ > 0x1D ||
      (result = 1.0, ((1LL << device_id_) & 0x2FFD787E) == 0)) {
    if (device_id_ == 17) {
      return 3.0;
    } else if ((unsigned int)device_id_ > 0x11) {
      result = 2.0;
      if (device_id_ == 28)
        return 3.0;
    } else {
      result = 1.0;
      if (device_id_ != 1 && (unsigned int)(device_id_ - 3) >= 2)
        return 2.0;
    }
  }
  return result;
}

void AdrenoMetricBase::add_required_countable(const std::string &group_name,
                                              uint32_t countable) {
  required_counters_.push_back({group_name, countable});
}

void AdrenoMetricBase::add_required_countable_only_for_lopc(
    const std::string &group_name, uint32_t countable) {
  if (is_lopc_) {
    add_required_countable(group_name, countable);
  }
}

void A6xMetric::add_required_countable(uint32_t type) {
  auto &factory = A6xCustomCountableFactory::instance();
  factory.populate_countables(device_id_);
  auto *countable = factory.get_countable_instance(
      static_cast<A6xCustomCountable::Type>(type));
  if (countable == nullptr) {
    return;
  }
  for (const auto &counter : countable->countables()) {
    add_required_countable(counter.group_name, counter.countable);
  }
}

bool A6xMetric::read_countable(uint32_t type, double &value) const {
  auto &factory = A6xCustomCountableFactory::instance();
  return read_countable_impl(counter_registry_, factory, device_id_,
                             static_cast<A6xCustomCountable::Type>(type),
                             value);
}

void A7xMetric::add_required_countable(uint32_t type) {
  auto &factory = A7xCustomCountableFactory::instance();
  factory.populate_countables(device_id_);
  auto *countable = factory.get_countable_instance(
      static_cast<A7xCustomCountable::Type>(type));
  if (countable == nullptr) {
    return;
  }
  for (const auto &counter : countable->countables()) {
    add_required_countable(counter.group_name, counter.countable);
  }
}

bool A7xMetric::read_countable(uint32_t type, double &value) const {
  auto &factory = A7xCustomCountableFactory::instance();
  return read_countable_impl(counter_registry_, factory, device_id_,
                             static_cast<A7xCustomCountable::Type>(type),
                             value);
}

void A8xMetric::add_required_countable(uint32_t type) {
  auto &factory = A8xCustomCountableFactory::instance();
  factory.populate_countables(device_id_);
  auto *countable = factory.get_countable_instance(
      static_cast<A8xCustomCountable::Type>(type));
  if (countable == nullptr) {
    return;
  }
  if (is_lopc_) {
    for (const auto &counter : countable->lopc_countables()) {
      add_required_countable(counter.group_name, counter.countable);
    }
  } else {
    for (const auto &counter : countable->countables()) {
      add_required_countable(counter.group_name, counter.countable);
    }
  }
}

bool A8xMetric::read_countable(uint32_t type, double &value) const {
  if (counter_registry_ == nullptr) {
    value = 0.0;
    return false;
  }
  auto &factory = A8xCustomCountableFactory::instance();
  factory.populate_countables(device_id_);
  auto *countable = factory.get_countable_instance(
      static_cast<A8xCustomCountable::Type>(type));
  if (countable == nullptr) {
    value = 0.0;
    return false;
  }
  const auto &countables =
      is_lopc_ ? countable->lopc_countables() : countable->countables();
  return sum_countables(counter_registry_, countables, value);
}
