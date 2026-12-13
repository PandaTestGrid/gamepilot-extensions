#ifndef HAPPY_ANDROID_DAEMON_CLIENT_WRITER_H
#define HAPPY_ANDROID_DAEMON_CLIENT_WRITER_H

#include "daemon.h"

#include <google/protobuf/message_lite.h>

#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <string>
#include <thread>

// 单连接写端：采集/日志只入队，阻塞 write 只在专用线程。
// 避免采集调度和 MetricWorker 卡在 write_mutex + write() 上。
class ClientWriter {
public:
  enum class DropPolicy {
    Never,      // 控制回包：等队列腾出空位
    KeepSample, // FPS/内存等 1Hz：满则先挤掉 GPU
    GpuSample,  // GPU 20Hz：满则丢本包
    IfBusy,     // 日志：队列已有积压则丢，绝不阻塞调用方
  };

  explicit ClientWriter(int client_fd);
  ~ClientWriter();

  ClientWriter(const ClientWriter &) = delete;
  ClientWriter &operator=(const ClientWriter &) = delete;

  bool post(message_type type, const google::protobuf::MessageLite &msg,
            DropPolicy policy);

  // 打断可能卡住的 write()，再 join 写线程。
  void shutdown_fd();
  void stop();

private:
  struct Frame {
    std::string wire;
    bool gpu = false;
  };

  void evict_gpu_until_fit_locked(size_t nbytes);

  void writer_loop();
  bool encode(message_type type, const google::protobuf::MessageLite &msg,
              std::string &out) const;
  bool can_accept_locked(size_t nbytes) const;
  void note_drop_locked();

  int fd_ = -1;
  std::mutex mu_;
  std::condition_variable cv_data_;
  std::condition_variable cv_space_;
  std::deque<Frame> queue_;
  size_t queued_bytes_ = 0;
  size_t dropped_ = 0;
  size_t last_logged_drops_ = 0;
  bool stop_ = false;
  std::thread thread_;
};

#endif
