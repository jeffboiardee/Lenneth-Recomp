#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <vector>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of Debugs::saveBinaryThreadFunc() (ELF 0x3a77bc), reached from CVPDataBase::AutoSave through
// _saveBinaryThread / Debugs::saveBinaryThread.
//
// The original starts a detached std::thread whose entry (ELF 0x3a86b0, generated/0x4a86b0.c) takes a heap pair
// { std::__thread_struct *, Debugs *this }, stores the thread_struct in libc++'s thread-local slot, writes every pending
// SAVE_TMP_ST entry (the vector at 0xb240c8) to the save directory through cocos2d::FileUtils, and posts its completion
// to the cocos thread with Scheduler::performFunctionInCocosThread.
//
// Here the entry runs synchronously on the calling thread. Translated code shares process-wide state (lift_sp_pass,
// lift_x8_pass, the data image), so running it on a second host thread is not safe; the save is small and the
// completion still arrives through the scheduler on the next frame, as before. asm2c turns the entry's libc++ thread
// plumbing (__thread_local_data, pthread_setspecific, ~__thread_struct) into no-ops, so the pair's first word is null.
void valkyrie_skill_memory_save_written(const char *name);  // lift/skill_memory_port.cpp

namespace {

constexpr unsigned long kSaveThreadEntry = 0x3a86b0UL;

void save_binary_thread_func(void *self) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_SAVE") != nullptr;
    if (trace) {
        const auto *b = *reinterpret_cast<const unsigned long *const *>(&LIFT_DATA_AT(0xb240c8));
        const auto *e = *reinterpret_cast<const unsigned long *const *>(&LIFT_DATA_AT(0xb240d0));
        std::fprintf(stderr, "save: writer runs, %ld queued, first \"%s\"\n", static_cast<long>(e - b) / 4,
                     b != e ? reinterpret_cast<const char *>(b[2]) : "");
    }
    // The queued files' names (SAVE_TMP_ST, 32 bytes each, the name at +0x10), for what is kept beside them.
    std::vector<std::string> names;
    {
        const auto *b = *reinterpret_cast<const unsigned long *const *>(&LIFT_DATA_AT(0xb240c8));
        const auto *e = *reinterpret_cast<const unsigned long *const *>(&LIFT_DATA_AT(0xb240d0));
        for (const unsigned long *q = b; q != nullptr && q + 4 <= e; q += 4) {
            if (q[2] != 0) names.emplace_back(reinterpret_cast<const char *>(q[2]));
        }
    }
    auto *pair = static_cast<std::uint64_t *>(lift_new(16));  // the entry frees it with operator delete
    pair[0] = 0;
    pair[1] = reinterpret_cast<std::uint64_t>(self);
    lift_fcall(kSaveThreadEntry, pair);
    for (const std::string &name : names) valkyrie_skill_memory_save_written(name.c_str());
}

}  // namespace

static lift_fn_register lift_reg_save_binary_thread_func(0x3a77bcUL,
                                                         reinterpret_cast<void *>(&save_binary_thread_func));
