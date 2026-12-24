#pragma once
extern "C" int backtrace(void **frames, int size);
extern "C" void backtrace_symbols_fd(void *const *frames, int size, int fd);
