#ifndef HAPPY_PERF_DAEMON_LOG_CLIENT_H
#define HAPPY_PERF_DAEMON_LOG_CLIENT_H

#include <cstdarg>

class ClientWriter;

void perfdeck_set_log_client(ClientWriter *writer);
void perfdeck_clear_log_client();

void perfdeck_forward_log(int android_log_level, const char *text);

void perfdeck_forward_logf(int android_log_level, const char *fmt, ...)
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 2, 3)))
#endif
    ;

#endif
