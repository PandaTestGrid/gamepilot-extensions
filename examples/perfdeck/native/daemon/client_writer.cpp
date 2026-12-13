#include "client_writer.h"

#include <cstdint>
#include <cstring>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/log.h>
#endif

#include <sys/socket.h>

namespace {

constexpr size_t k_max_message_size = 1024 * 1024 * 20;
constexpr size_t k_max_queue_bytes = 2 * 1024 * 1024;
constexpr size_t k_max_queue_items = 256;
constexpr size_t k_log_drop_bytes = 64 * 1024;
constexpr size_t k_drop_log_interval = 200;

thread_local bool g_in_writer_loop = false;

bool write_full(int fd, const void *buf, size_t n) {
  const char *p = static_cast<const char *>(buf);
  while (n > 0) {
    const ssize_t w = ::write(fd, p, n);
    if (w <= 0) {
      return false;
    }
    p += static_cast<size_t>(w);
    n -= static_cast<size_t>(w);
  }
  return true;
}

} // namespace

ClientWriter::ClientWriter(int client_fd) : fd_(client_fd) {
  thread_ = std::thread([this]() { writer_loop(); });
}

ClientWriter::~ClientWriter() { stop(); }

bool ClientWriter::encode(message_type type,
                          const google::protobuf::MessageLite &msg,
                          std::string &out) const {
  std::string body;
  if (!msg.SerializeToString(&body)) {
    return false;
  }
  const uint32_t len = static_cast<uint32_t>(body.size());
  if (len > k_max_message_size) {
    return false;
  }
  out.resize(5 + body.size());
  out[0] = static_cast<char>(static_cast<unsigned char>(type));
  out[1] = static_cast<char>((len >> 24) & 0xff);
  out[2] = static_cast<char>((len >> 16) & 0xff);
  out[3] = static_cast<char>((len >> 8) & 0xff);
  out[4] = static_cast<char>(len & 0xff);
  if (!body.empty()) {
    std::memcpy(&out[5], body.data(), body.size());
  }
  return true;
}

bool ClientWriter::can_accept_locked(size_t nbytes) const {
  if (queue_.empty()) {
    return true;
  }
  if (queue_.size() >= k_max_queue_items) {
    return false;
  }
  if (queued_bytes_ + nbytes > k_max_queue_bytes) {
    return false;
  }
  return true;
}

void ClientWriter::note_drop_locked() {
  ++dropped_;
  if (dropped_ - last_logged_drops_ < k_drop_log_interval) {
    return;
  }
  last_logged_drops_ = dropped_;
#ifdef __ANDROID__
  __android_log_print(ANDROID_LOG_WARN, "PerfDeckDaemon",
                      "[PerfDeckDaemon] client writer drop samples/logs: "
                      "dropped=%zu queued=%zu bytes=%zu",
                      dropped_, queue_.size(), queued_bytes_);
#endif
}

bool ClientWriter::post(message_type type,
                        const google::protobuf::MessageLite &msg,
                        DropPolicy policy) {
  if (g_in_writer_loop) {
    return false;
  }

  std::string wire;
  if (!encode(type, msg, wire)) {
    return false;
  }

  std::unique_lock<std::mutex> lock(mu_);
  if (stop_) {
    return false;
  }

  if (policy == DropPolicy::IfBusy) {
    if (queued_bytes_ > k_log_drop_bytes) {
      note_drop_locked();
      return false;
    }
  } else if (policy == DropPolicy::GpuSample) {
    if (!can_accept_locked(wire.size())) {
      note_drop_locked();
      return false;
    }
  } else if (policy == DropPolicy::KeepSample) {
    evict_gpu_until_fit_locked(wire.size());
    if (!can_accept_locked(wire.size())) {
      note_drop_locked();
      return false;
    }
  } else {
    cv_space_.wait(lock, [this, nbytes = wire.size()]() {
      return stop_ || can_accept_locked(nbytes);
    });
    if (stop_) {
      return false;
    }
  }

  queued_bytes_ += wire.size();
  queue_.push_back(Frame{std::move(wire), policy == DropPolicy::GpuSample});
  cv_data_.notify_one();
  return true;
}

void ClientWriter::evict_gpu_until_fit_locked(size_t nbytes) {
  auto it = queue_.begin();
  while (it != queue_.end() && !can_accept_locked(nbytes)) {
    if (!it->gpu) {
      ++it;
      continue;
    }
    queued_bytes_ -= it->wire.size();
    it = queue_.erase(it);
    note_drop_locked();
  }
}

void ClientWriter::writer_loop() {
  g_in_writer_loop = true;
  for (;;) {
    Frame frame;
    {
      std::unique_lock<std::mutex> lock(mu_);
      cv_data_.wait(lock, [this]() { return stop_ || !queue_.empty(); });
      if (stop_ && queue_.empty()) {
        break;
      }
      frame = std::move(queue_.front());
      queue_.pop_front();
      queued_bytes_ -= frame.wire.size();
      cv_space_.notify_all();
    }
    if (!write_full(fd_, frame.wire.data(), frame.wire.size())) {
      std::lock_guard<std::mutex> lock(mu_);
      stop_ = true;
      queue_.clear();
      queued_bytes_ = 0;
      cv_space_.notify_all();
      break;
    }
  }
  g_in_writer_loop = false;
}

void ClientWriter::shutdown_fd() {
  if (fd_ >= 0) {
    ::shutdown(fd_, SHUT_RDWR);
  }
}

void ClientWriter::stop() {
  {
    std::lock_guard<std::mutex> lock(mu_);
    stop_ = true;
    cv_data_.notify_all();
    cv_space_.notify_all();
  }
  if (thread_.joinable()) {
    thread_.join();
  }
}
