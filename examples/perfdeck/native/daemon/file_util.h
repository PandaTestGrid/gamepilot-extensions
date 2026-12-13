#ifndef HAPPY_ANDROID_DAEMON_FILE_UTIL_H
#define HAPPY_ANDROID_DAEMON_FILE_UTIL_H

#include <cstdio>
#include <memory>

void close_file(FILE* fp);

void close_pipe(FILE* fp);

using file_ptr = std::unique_ptr<FILE, decltype(&close_file)>;
using pipe_ptr = std::unique_ptr<FILE, decltype(&close_pipe)>;

// RAII 版 popen/fopen，调用方无需手动 pclose/fclose
pipe_ptr util_popen(const char* command, const char* mode);
file_ptr util_fopen(const char* path, const char* mode);

#endif  // HAPPY_ANDROID_DAEMON_FILE_UTIL_H