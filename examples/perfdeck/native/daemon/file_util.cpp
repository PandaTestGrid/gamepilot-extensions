#include "file_util.h"

void close_file(FILE* fp) {
  if (fp) {
    fclose(fp);
  }
}

void close_pipe(FILE* fp) {
  if (fp) {
    pclose(fp);
  }
}

pipe_ptr util_popen(const char* command, const char* mode) {
  return pipe_ptr(popen(command, mode), close_pipe);
}

file_ptr util_fopen(const char* path, const char* mode) {
  return file_ptr(fopen(path, mode), close_file);
}