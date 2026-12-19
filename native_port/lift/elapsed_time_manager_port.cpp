#include <cstdint>
#include <sys/time.h>

#include "native_port/lift/ghidra_shim.h"

// Hand port of ElapsedTimeManager::nowRawTime(), ELF 0x3cdf04.
// Returns gettimeofday seconds * 1000000 + microseconds, as the decompile does with the 1000000 multiply-add.
static std::uint64_t elapsed_time_manager_now_raw_time() {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    return static_cast<std::uint64_t>(tv.tv_sec) * 1000000u + static_cast<std::uint64_t>(tv.tv_usec);
}

static lift_fn_register lift_reg_elapsed_time_now_raw(0x3cdf04UL,
                                                      reinterpret_cast<void *>(&elapsed_time_manager_now_raw_time));
