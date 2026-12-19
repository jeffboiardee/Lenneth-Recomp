#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Scheduler::resumeTarget (Ghidra 0x7522f8, vaddr 0x7522f8). Divergence: only the
// update-entry half is ported. It clears the paused flag on the target's update list entry, found by
// walking the three update lists, not through the target-keyed update hash. The timer-hash half (paused
// flag at timer entry +0x21) is not ported, so schedule(selector) timers on a paused target stay paused.

namespace {

constexpr unsigned long kUpdateListHeads[3] = {0x10, 0x18, 0x20};
constexpr unsigned long kListNext = 0x08;
constexpr unsigned long kListFunctor = 0x30;
// The scheduled functor lives in the entry's small buffer at +0x10; the captured Node* is at functor+0x8.
constexpr unsigned long kListCapturedNode = 0x18;
constexpr unsigned long kListPaused = 0x4c;

template <typename T>
T &field(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void cocos2d_Scheduler_resumeTarget(Scheduler *self, void *target) {
    for (unsigned long head_off : kUpdateListHeads) {
        for (void *entry = field<void *>(self, head_off); entry != nullptr; entry = field<void *>(entry, kListNext)) {
            if (field<void *>(entry, kListCapturedNode) == target) {
                field<unsigned char>(entry, kListPaused) = 0;
            }
        }
    }
}

static lift_fn_register lift_reg_scheduler_resume_target(0x7522f8UL,
                                                         reinterpret_cast<void *>(&cocos2d_Scheduler_resumeTarget));

}  // namespace
