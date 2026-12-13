#include "dex_process.h"

#include "dex_client.h"
#include "log.h"

#include <atomic>
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <string>
#include <sys/stat.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
#include <vector>

namespace {

std::atomic<pid_t> g_dex_pid{-1};
std::atomic<bool> g_watchdog_running{false};

void kill_existing_dex() {
  DIR *dir = opendir("/proc");
  if (!dir)
    return;

  std::vector<pid_t> targets;
  struct dirent *entry;
  while ((entry = readdir(dir)) != nullptr) {
    char *end;
    pid_t pid = static_cast<pid_t>(strtol(entry->d_name, &end, 10));
    if (*end != '\0' || pid <= 0)
      continue;

    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
    FILE *fp = fopen(path, "r");
    if (!fp)
      continue;
    char buf[512]{};
    size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
    fclose(fp);
    buf[n] = '\0';
    for (size_t j = 0; j < n; ++j)
      if (buf[j] == '\0')
        buf[j] = ' ';

    if (strstr(buf, kDexFileName) != nullptr ||
        strstr(buf, "happy_perf.dex") != nullptr) {
      targets.push_back(pid);
    }
  }
  closedir(dir);

  if (targets.empty())
    return;

  for (pid_t pid : targets) {
    info_log("dex_process: killing existing dex pid=%d", pid);
    kill(pid, SIGTERM);
  }

  for (pid_t pid : targets) {
    for (int i = 0; i < 50; ++i) {
      if (kill(pid, 0) < 0)
        break;
      usleep(100000);
    }
    if (kill(pid, 0) == 0) {
      info_log("dex_process: force killing dex pid=%d", pid);
      kill(pid, SIGKILL);
      usleep(200000);
    }
  }
  g_dex_pid.store(-1);
}

pid_t launch_dex() {
  if (access(kDexRemotePath, R_OK) != 0) {
    info_log("dex_process: dex not found at %s, skipping", kDexRemotePath);
    return -1;
  }

  kill_existing_dex();

  // kill 后等待 socket 释放（abstract namespace socket 在进程退出后自动释放）
  usleep(500000);

  // 确保 dalvik-cache 目录存在，ART 需要写入编译缓存
  mkdir("/data/local/tmp/dalvik-cache", 0755);

  pid_t pid = fork();
  if (pid < 0) {
    error_log("dex_process: fork failed: %s", strerror(errno));
    return -1;
  }
  if (pid == 0) {
    setsid();
    setenv("ANDROID_DATA", "/data/local/tmp", 1);

    char classpath_arg[640];
    snprintf(classpath_arg, sizeof(classpath_arg), "-Djava.class.path=%s",
             kDexRemotePath);

    execl("/system/bin/app_process", "app_process", classpath_arg,
          "/data/local/tmp", "com.happyperf.automation.Main", nullptr);
    _exit(1);
  }
  info_log("dex_process: launched pid=%d", pid);
  g_dex_pid.store(pid);
  return pid;
}

void dex_watchdog(pid_t initial_pid) {
  pid_t child = initial_pid;
  while (g_watchdog_running.load()) {
    int status = 0;
    pid_t exited = waitpid(child, &status, 0);
    if (exited <= 0)
      break;

    if (!g_watchdog_running.load())
      break;

    if (WIFEXITED(status)) {
      info_log("dex_process: exited (pid=%d code=%d), restarting...", child,
               WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      info_log("dex_process: killed (pid=%d signal=%d), restarting...", child,
               WTERMSIG(status));
    }

    sleep(3);
    child = launch_dex();
    if (child < 0) {
      error_log("dex_process: relaunch failed, watchdog exit");
      break;
    }
  }
}

} // namespace

void start_dex_process() {
  if (g_watchdog_running.load())
    return;

  pid_t pid = launch_dex();
  if (pid < 0)
    return;

  g_watchdog_running.store(true);
  std::thread(dex_watchdog, pid).detach();

  // 等待 dex 就绪（最多 5 秒）
  for (int i = 0; i < 25; ++i) {
    if (!DexClient::query("HELLO").empty()) {
      info_log("dex_process: dex ready");
      break;
    }
    usleep(200000);
  }
}

void stop_dex_process() {
  g_watchdog_running.store(false);
  kill_existing_dex();
}
