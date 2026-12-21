#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Scheduler::update (Ghidra 0x852f40, vaddr 0x752f40). The generated body failed to
// compile.
//
// Also cocos2d::Scheduler::performFunctionInCocosThread (vaddr 0x752e98), which the translated code cannot reach:
// the original locks a std::mutex and appends a copy of the std::function to Scheduler::_functionsToPerform. The
// game runs on one host thread, so the copy goes to a host queue instead, and Scheduler::update calls and destroys
// the queued functions after the timers, as cocos2d-x 3.13 does. The std::function (libc++, 0x20 bytes) holds its
// __base pointer at +0x20 (pointing at itself when the functor is stored inline); the __base vtable has __clone() at +0x10, destroy_deallocate() at +0x28 and operator() at
// +0x30 (slots hold code vaddrs, resolved by lift_icall).

#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

std::vector<void *> g_functions_to_perform;

void perform_function_in_cocos_thread(void * /*self*/, const void *function) {
    void *base = *reinterpret_cast<void *const *>(static_cast<const unsigned char *>(function) + 0x20);
    if (base == nullptr) return;
    unsigned char *vt = *reinterpret_cast<unsigned char **>(base);
    if (std::getenv("VALKYRIE_TRACE_SAVE") != nullptr)
        std::fprintf(stderr, "perform in cocos thread: vtable 0x%lx\n", static_cast<unsigned long>(reinterpret_cast<uintptr_t>(vt)));
    g_functions_to_perform.push_back(reinterpret_cast<void *>(lift_icall(vt + 0x10, base)));
}

void run_functions_to_perform() {
    std::vector<void *> todo;
    todo.swap(g_functions_to_perform);
    for (void *base : todo) {
        unsigned char *vt = *reinterpret_cast<unsigned char **>(base);
        lift_icall(vt + 0x30, base);
        lift_icall(vt + 0x28, base);
    }
}

constexpr unsigned long kHashHead = 0x30;
constexpr unsigned long kHashCurrent = 0x38;
constexpr unsigned long kHashRemoveFlag = 0x40;
constexpr unsigned long kUpdatingFlag = 0x41;
constexpr unsigned long kUpdateListHeads[3] = {0x10, 0x18, 0x20};

constexpr unsigned long kListNext = 0x08;
constexpr unsigned long kListTarget = 0x30;
constexpr unsigned long kListPaused = 0x4c;
constexpr unsigned long kListMarked = 0x4d;

// Hash entry: +0x00 timer array (count at +0x00, data pointer at +0x10), +0x10 index, +0x18 current timer,
// +0x20 release flag, +0x21 paused flag, +0x38 next entry.
constexpr unsigned long kEntryTimers = 0x00;
constexpr unsigned long kEntryIndex = 0x10;
constexpr unsigned long kEntryCurrentTimer = 0x18;
constexpr unsigned long kEntryReleaseFlag = 0x20;
constexpr unsigned long kEntryPaused = 0x21;
constexpr unsigned long kEntryNext = 0x38;

// Scheduler::removeUpdateFromHash (vaddr 0x751d50, hand-ported in scheduler_port.cpp) and
// Scheduler::removeHashElement (vaddr 0x7502fc).
constexpr unsigned long kRemoveUpdateFromHashVaddr = 0x751d50UL;
constexpr unsigned long kRemoveHashElementVaddr = 0x7502fcUL;

template <typename T>
T &field(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void run_update_list(void *head, float dt) {
    void *entry = head;
    while (entry != nullptr) {
        void *next = field<void *>(entry, kListNext);
        if (field<unsigned char>(entry, kListPaused) == 0 && field<unsigned char>(entry, kListMarked) == 0) {
            void *target = field<void *>(entry, kListTarget);
            if (target == nullptr) {
                std::abort();
            }
            float value = dt;
            unsigned long vtable = *reinterpret_cast<unsigned long *>(target);
            lift_icall(reinterpret_cast<void *>(vtable + 0x30), target, &value);
        }
        entry = next;
    }
}

void run_hash_timers(Scheduler *self, float dt) {
    void *entry = field<void *>(self, kHashHead);
    while (entry != nullptr) {
        void *next = field<void *>(entry, kEntryNext);
        field<void *>(self, kHashCurrent) = entry;
        field<unsigned char>(self, kHashRemoveFlag) = 0;

        if (field<unsigned char>(entry, kEntryPaused) == 0) {
            unsigned char *timers = field<unsigned char *>(entry, kEntryTimers);
            field<int>(entry, kEntryIndex) = 0;
            while (field<long>(timers, 0x00) > field<int>(entry, kEntryIndex)) {
                int index = field<int>(entry, kEntryIndex);
                void *timer = field<void **>(timers, 0x10)[index];
                field<unsigned char>(entry, kEntryReleaseFlag) = 0;
                field<void *>(entry, kEntryCurrentTimer) = timer;
                lift_fcall(0x74f540UL, timer, dt);
                if (field<unsigned char>(entry, kEntryReleaseFlag) != 0) {
                    cocos2d_Ref_release(reinterpret_cast<Ref *>(timer));
                }
                field<void *>(entry, kEntryCurrentTimer) = nullptr;
                field<int>(entry, kEntryIndex) = index + 1;
                timers = field<unsigned char *>(entry, kEntryTimers);
            }
        }

        if (field<unsigned char>(self, kHashRemoveFlag) != 0 &&
            field<long>(field<unsigned char *>(entry, kEntryTimers), 0x00) == 0) {
            lift_fcall(kRemoveHashElementVaddr, self, entry);
        }
        entry = next;
    }
}

void remove_marked_updates(Scheduler *self, void *head) {
    void *entry = head;
    while (entry != nullptr) {
        void *next = field<void *>(entry, kListNext);
        if (field<unsigned char>(entry, kListMarked) != 0) {
            lift_fcall(kRemoveUpdateFromHashVaddr, self, entry);
        }
        entry = next;
    }
}

}  // namespace

void cocos2d_Scheduler_update(Scheduler *self, float dt) {
    float scaled = dt;
    float time_scale = field<float>(self, 0x0c);
    if (time_scale != 1.0f) {
        scaled = time_scale * dt;
    }

    field<unsigned char>(self, kUpdatingFlag) = 1;
    for (unsigned long head_off : kUpdateListHeads) {
        run_update_list(field<void *>(self, head_off), scaled);
    }
    run_hash_timers(self, scaled);
    for (unsigned long head_off : kUpdateListHeads) {
        remove_marked_updates(self, field<void *>(self, head_off));
    }
    field<unsigned char>(self, kUpdatingFlag) = 0;
    field<void *>(self, kHashCurrent) = nullptr;
    run_functions_to_perform();
}

static lift_fn_register lift_reg_perform_function_in_cocos_thread(
    0x752e98UL, reinterpret_cast<void *>(&perform_function_in_cocos_thread));
static lift_fn_register lift_reg_scheduler_update(0x752f40UL, reinterpret_cast<void *>(&cocos2d_Scheduler_update));
