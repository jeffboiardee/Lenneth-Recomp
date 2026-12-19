// Host stand-in for the NDK <android/log.h>. Logs go to stderr with the Android priority and tag.
#pragma once

#include <cstdarg>
#include <cstdio>

#define ANDROID_LOG_VERBOSE 2
#define ANDROID_LOG_DEBUG 3
#define ANDROID_LOG_INFO 4
#define ANDROID_LOG_WARN 5
#define ANDROID_LOG_ERROR 6

static inline int __android_log_print(int prio, const char* tag, const char* fmt, ...) {
  std::fprintf(stderr, "[%d/%s] ", prio, tag);
  va_list args;
  va_start(args, fmt);
  int rc = std::vfprintf(stderr, fmt, args);
  va_end(args);
  std::fputc('\n', stderr);
  return rc;
}
