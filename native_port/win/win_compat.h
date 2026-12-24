#pragma once
// Included ahead of every translated build source (CMakeLists.txt: Windows, and Linux x86-64): the calling-convention
// adapters, and on Windows the POSIX calls MinGW-w64 lacks.
#ifdef __cplusplus
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>

#include "native_port/win/lift_abi.h"

#ifdef _WIN32
#include <direct.h>
#include <io.h>

static inline int mkdir(const char *path, int) { return ::_mkdir(path); }
static inline int fsync(int fd) { return ::_commit(fd); }

// POSIX rename replaces an existing file; the Windows C runtime's fails.
int lift_win_rename(const char *from, const char *to);
// Folder of the running program, with forward slashes.
std::string lift_win_exe_dir();
unsigned int arc4random();
int posix_memalign(void **out, std::size_t alignment, std::size_t size);
#else
#include <cstdio>
// The translated sources call this for std::rename (Windows needs it); POSIX rename already replaces.
static inline int lift_win_rename(const char *from, const char *to) { return std::rename(from, to); }
#endif  // _WIN32
#endif
