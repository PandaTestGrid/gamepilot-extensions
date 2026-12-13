#include "adreno_custom_countable_factory.h"

#include "adreno_counter_registry.h"

namespace {

bool uses_a6x_sp_counters(int device_id) {
  return device_id >= 0 && device_id <= 29 &&
         ((1LL << device_id) & 0x2E010000LL) != 0;
}

bool uses_compact_a7x_memory_layout(int device_id) {
  return (device_id & ~0x4) == 34;
}

bool is_special_a8x_beats_device(int device_id) {
  return device_id == 57 || device_id == 58;
}

template <typename CountableT, size_t N>
CountableT *get_countable_instance_impl(
    const std::array<CountableT *, N> &countables,
    AdrenoCustomCountableType type) {
  const size_t index = static_cast<size_t>(type);
  if (index >= countables.size()) {
    return nullptr;
  }
  return countables[index];
}

template <typename CountableT>
void populate_countables_impl(int device_id, CountableT &quads,
                              CountableT &pixels,
                              CountableT &read_beats_client_cp,
                              CountableT &read_beats_total,
                              CountableT &write_beats_total,
                              CountableT &rw_beats_total) {
  quads.ensure_populated(device_id);
  pixels.ensure_populated(device_id);
  read_beats_client_cp.ensure_populated(device_id);
  read_beats_total.ensure_populated(device_id);
  write_beats_total.ensure_populated(device_id);
  rw_beats_total.ensure_populated(device_id);
}

double read_selected_countables(
    const AdrenoCounterRegistry &registry,
    const std::vector<AdrenoCustomCountableBase::CountableInfo> &countables) {
  double total = 0.0;
  for (const auto &countable : countables) {
    const uint64_t value =
        registry.delta_value(countable.group_name, countable.countable);
    if (value == ~0ULL) {
      return 0.0;
    }
    total += static_cast<double>(value);
  }
  return total;
}

} // namespace

const std::vector<AdrenoCustomCountableBase::CountableInfo> &
AdrenoCustomCountableBase::countables() const {
  return countables_;
}

bool AdrenoCustomCountableBase::is_populated() const { return populated_; }

void AdrenoCustomCountableBase::ensure_populated(int device_id) {
  if (!populated_) {
    populate_countables_list(device_id);
  }
}

double AdrenoCustomCountableBase::read_value(
    const AdrenoCounterRegistry &registry) const {
  return read_selected_countables(registry, countables_);
}

void AdrenoCustomCountableBase::add_countable(const std::string &group_name,
                                              uint32_t countable) {
  countables_.push_back({group_name, countable});
}

void AdrenoCustomCountableBase::mark_populated() { populated_ = true; }

const std::vector<AdrenoCustomCountableBase::CountableInfo> &
AdrenoCustomCountableWithAlternateBase::alternate_countables() const {
  return alternate_countables_;
}

double AdrenoCustomCountableWithAlternateBase::read_value(
    const AdrenoCounterRegistry &registry,
    bool use_alternate_countables) const {
  return use_alternate_countables
             ? read_selected_countables(registry, alternate_countables_)
             : AdrenoCustomCountableBase::read_value(registry);
}

void AdrenoCustomCountableWithAlternateBase::add_alternate_countable(
    const std::string &group_name, uint32_t countable) {
  alternate_countables_.push_back({group_name, countable});
}

const std::vector<A8xCustomCountable::CountableInfo> &
A8xCustomCountable::lopc_countables() const {
  return alternate_countables();
}

double A8xCustomCountable::read_value(const AdrenoCounterRegistry &registry,
                                      bool use_lopc_countables) const {
  return AdrenoCustomCountableWithAlternateBase::read_value(
      registry, use_lopc_countables);
}

void A8xCustomCountable::add_lopc_countable(const std::string &group_name,
                                            uint32_t countable) {
  add_alternate_countable(group_name, countable);
}

void A6xQuadsCountable::populate_countables_list(int device_id) {
  if (uses_a6x_sp_counters(device_id)) {
    add_countable("SP", 99);
  } else {
    add_countable("HLSQ", 8);
  }
  mark_populated();
}

void A6xPixelsCountable::populate_countables_list(int device_id) {
  if (uses_a6x_sp_counters(device_id)) {
    add_countable("SP", 101);
  } else {
    add_countable("HLSQ", 19);
  }
  mark_populated();
}

void A6xReadBeatsClientCpCountable::populate_countables_list(int device_id) {
  if (device_id == 15) {
    add_countable("VBIF", 43);
  } else {
    add_countable("GBIF", 24);
  }
  mark_populated();
}

void A6xReadBeatsTotalCountable::populate_countables_list(int device_id) {
  if (device_id == 15) {
    add_countable("VBIF", 63);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
  }
  mark_populated();
}

void A6xWriteBeatsTotalCountable::populate_countables_list(int device_id) {
  if (device_id == 15) {
    add_countable("VBIF", 84);
  } else {
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
  }
  mark_populated();
}

void A6xRWBeatsTotalCountable::populate_countables_list(int device_id) {
  if (device_id == 15) {
    add_countable("VBIF", 85);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
  }
  mark_populated();
}

void A7xQuadsCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("SP", 99);
  mark_populated();
}

void A7xPixelsCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("SP", 101);
  mark_populated();
}

void A7xReadBeatsClientCpCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("GBIF", 24);
  mark_populated();
}

void A7xReadBeatsTotalCountable::populate_countables_list(int device_id) {
  if (uses_compact_a7x_memory_layout(device_id)) {
    add_countable("GBIF", 150);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
  }
  mark_populated();
}

void A7xWriteBeatsTotalCountable::populate_countables_list(int device_id) {
  if (uses_compact_a7x_memory_layout(device_id)) {
    add_countable("GBIF", 151);
  } else {
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
  }
  mark_populated();
}

void A7xRWBeatsTotalCountable::populate_countables_list(int device_id) {
  if (uses_compact_a7x_memory_layout(device_id)) {
    add_countable("GBIF", 150);
    add_countable("GBIF", 151);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
  }
  mark_populated();
}

void A8xQuadsCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("SP", 99);
  add_lopc_countable("SP", 99);
  mark_populated();
}

void A8xPixelsCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("SP", 101);
  add_lopc_countable("SP", 101);
  mark_populated();
}

void A8xReadBeatsClientCpCountable::populate_countables_list(int device_id) {
  (void)device_id;
  add_countable("GBIF", 10);
  add_countable("GBIF", 11);
  add_lopc_countable("CP", 58);
  mark_populated();
}

void A8xReadBeatsTotalCountable::populate_countables_list(int device_id) {
  if (is_special_a8x_beats_device(device_id)) {
    add_countable("GBIF", 150);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
    add_lopc_countable("CP", 58);
    add_lopc_countable("UCHE", 32);
    add_lopc_countable("UCHE", 33);
    add_lopc_countable("CMP", 4);
  }
  mark_populated();
}

void A8xWriteBeatsTotalCountable::populate_countables_list(int device_id) {
  if (is_special_a8x_beats_device(device_id)) {
    add_countable("GBIF", 151);
  } else {
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
    add_lopc_countable("CP", 59);
    add_lopc_countable("UCHE", 34);
    add_lopc_countable("UCHE", 35);
    add_lopc_countable("CMP", 5);
  }
  mark_populated();
}

void A8xRWBeatsTotalCountable::populate_countables_list(int device_id) {
  if (is_special_a8x_beats_device(device_id)) {
    add_countable("GBIF", 150);
    add_countable("GBIF", 151);
  } else {
    add_countable("GBIF", 34);
    add_countable("GBIF", 35);
    add_countable("GBIF", 46);
    add_countable("GBIF", 47);
    add_lopc_countable("CP", 58);
    add_lopc_countable("UCHE", 32);
    add_lopc_countable("UCHE", 33);
    add_lopc_countable("CMP", 4);
    add_lopc_countable("CP", 59);
    add_lopc_countable("UCHE", 34);
    add_lopc_countable("UCHE", 35);
    add_lopc_countable("CMP", 5);
  }
  mark_populated();
}

A6xCustomCountableFactory &A6xCustomCountableFactory::instance() {
  static A6xCustomCountableFactory factory;
  return factory;
}

A6xCustomCountableFactory::A6xCustomCountableFactory()
    : countables_{&quads_, &read_beats_client_cp_, &read_beats_total_,
                  &write_beats_total_, &rw_beats_total_, &pixels_} {}

A6xCustomCountable *A6xCustomCountableFactory::get_countable_instance(
    A6xCustomCountable::Type type) {
  return get_countable_instance_impl(countables_, type);
}

void A6xCustomCountableFactory::populate_countables(int device_id) {
  populate_countables_impl<A6xCustomCountable>(
      device_id, quads_, pixels_, read_beats_client_cp_, read_beats_total_,
      write_beats_total_, rw_beats_total_);
}

A7xCustomCountableFactory &A7xCustomCountableFactory::instance() {
  static A7xCustomCountableFactory factory;
  return factory;
}

A7xCustomCountableFactory::A7xCustomCountableFactory()
    : countables_{&quads_, &read_beats_client_cp_, &read_beats_total_,
                  &write_beats_total_, &rw_beats_total_, &pixels_} {}

A7xCustomCountable *A7xCustomCountableFactory::get_countable_instance(
    A7xCustomCountable::Type type) {
  return get_countable_instance_impl(countables_, type);
}

void A7xCustomCountableFactory::populate_countables(int device_id) {
  populate_countables_impl<A7xCustomCountable>(
      device_id, quads_, pixels_, read_beats_client_cp_, read_beats_total_,
      write_beats_total_, rw_beats_total_);
}

A8xCustomCountableFactory &A8xCustomCountableFactory::instance() {
  static A8xCustomCountableFactory factory;
  return factory;
}

A8xCustomCountableFactory::A8xCustomCountableFactory()
    : countables_{&quads_, &read_beats_client_cp_, &read_beats_total_,
                  &write_beats_total_, &rw_beats_total_, &pixels_} {}

A8xCustomCountable *A8xCustomCountableFactory::get_countable_instance(
    A8xCustomCountable::Type type) {
  return get_countable_instance_impl(countables_, type);
}

void A8xCustomCountableFactory::populate_countables(int device_id) {
  populate_countables_impl<A8xCustomCountable>(
      device_id, quads_, pixels_, read_beats_client_cp_, read_beats_total_,
      write_beats_total_, rw_beats_total_);
}
