#ifndef HAPPY_ANDROID_DAEMON_ADRENO_CUSTOM_COUNTABLE_FACTORY_H
#define HAPPY_ANDROID_DAEMON_ADRENO_CUSTOM_COUNTABLE_FACTORY_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

class AdrenoCounterRegistry;

enum class AdrenoCustomCountableType : uint32_t {
  quads = 0,
  read_beats_client_cp = 1,
  read_beats_total = 2,
  write_beats_total = 3,
  rw_beats_total = 4,
  pixels = 5,
};

class AdrenoCustomCountableBase {
public:
  struct CountableInfo {
    std::string group_name;
    uint32_t countable = 0;
  };

  virtual ~AdrenoCustomCountableBase() = default;

  const std::vector<CountableInfo> &countables() const;
  bool is_populated() const;
  void ensure_populated(int device_id);

  double read_value(const AdrenoCounterRegistry &registry) const;

protected:
  virtual void populate_countables_list(int device_id) = 0;

  void add_countable(const std::string &group_name, uint32_t countable);
  void mark_populated();

private:
  std::vector<CountableInfo> countables_;
  bool populated_ = false;
};

class AdrenoCustomCountableWithAlternateBase : public AdrenoCustomCountableBase {
public:
  const std::vector<CountableInfo> &alternate_countables() const;
  double read_value(const AdrenoCounterRegistry &registry,
                    bool use_alternate_countables) const;

protected:
  void add_alternate_countable(const std::string &group_name,
                               uint32_t countable);

private:
  std::vector<CountableInfo> alternate_countables_;
};

class A6xCustomCountable : public AdrenoCustomCountableBase {
public:
  using Type = AdrenoCustomCountableType;
  using CountableInfo = AdrenoCustomCountableBase::CountableInfo;
};

class A7xCustomCountable : public AdrenoCustomCountableBase {
public:
  using Type = AdrenoCustomCountableType;
  using CountableInfo = AdrenoCustomCountableBase::CountableInfo;
};

class A8xCustomCountable : public AdrenoCustomCountableWithAlternateBase {
public:
  using Type = AdrenoCustomCountableType;
  using CountableInfo = AdrenoCustomCountableBase::CountableInfo;

  const std::vector<CountableInfo> &lopc_countables() const;
  double read_value(const AdrenoCounterRegistry &registry,
                    bool use_lopc_countables) const;

protected:
  void add_lopc_countable(const std::string &group_name, uint32_t countable);
};

class A6xQuadsCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xPixelsCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xReadBeatsClientCpCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xReadBeatsTotalCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xWriteBeatsTotalCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xRWBeatsTotalCountable final : public A6xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xQuadsCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xPixelsCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xReadBeatsClientCpCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xReadBeatsTotalCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xWriteBeatsTotalCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A7xRWBeatsTotalCountable final : public A7xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xQuadsCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xPixelsCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xReadBeatsClientCpCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xReadBeatsTotalCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xWriteBeatsTotalCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A8xRWBeatsTotalCountable final : public A8xCustomCountable {
protected:
  void populate_countables_list(int device_id) override;
};

class A6xCustomCountableFactory {
public:
  static A6xCustomCountableFactory &instance();

  A6xCustomCountable *get_countable_instance(A6xCustomCountable::Type type);
  void populate_countables(int device_id);

private:
  A6xCustomCountableFactory();

  A6xQuadsCountable quads_;
  A6xPixelsCountable pixels_;
  A6xReadBeatsClientCpCountable read_beats_client_cp_;
  A6xReadBeatsTotalCountable read_beats_total_;
  A6xWriteBeatsTotalCountable write_beats_total_;
  A6xRWBeatsTotalCountable rw_beats_total_;
  std::array<A6xCustomCountable *, 6> countables_;
};

class A7xCustomCountableFactory {
public:
  static A7xCustomCountableFactory &instance();

  A7xCustomCountable *get_countable_instance(A7xCustomCountable::Type type);
  void populate_countables(int device_id);

private:
  A7xCustomCountableFactory();

  A7xQuadsCountable quads_;
  A7xPixelsCountable pixels_;
  A7xReadBeatsClientCpCountable read_beats_client_cp_;
  A7xReadBeatsTotalCountable read_beats_total_;
  A7xWriteBeatsTotalCountable write_beats_total_;
  A7xRWBeatsTotalCountable rw_beats_total_;
  std::array<A7xCustomCountable *, 6> countables_;
};

class A8xCustomCountableFactory {
public:
  static A8xCustomCountableFactory &instance();

  A8xCustomCountable *get_countable_instance(A8xCustomCountable::Type type);
  void populate_countables(int device_id);

private:
  A8xCustomCountableFactory();

  A8xQuadsCountable quads_;
  A8xPixelsCountable pixels_;
  A8xReadBeatsClientCpCountable read_beats_client_cp_;
  A8xReadBeatsTotalCountable read_beats_total_;
  A8xWriteBeatsTotalCountable write_beats_total_;
  A8xRWBeatsTotalCountable rw_beats_total_;
  std::array<A8xCustomCountable *, 6> countables_;
};

#endif // HAPPY_ANDROID_DAEMON_ADRENO_CUSTOM_COUNTABLE_FACTORY_H
