#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::cleanup (Ghidra 0x7fe7a0, vaddr 0x6fe7a0). Removes the node's actions and scheduled
// callbacks, then calls cleanup (vtable slot +0x330) on each child. Callees are reached by ELF address:
// ActionManager::removeAllActionsFromTarget at 0x7b8a04 and Scheduler::unscheduleAllForTarget at 0x752148.

namespace {

void cocos2d_Node_cleanup(void *self) {
    unsigned char *node = static_cast<unsigned char *>(self);
    void *actionManager = *reinterpret_cast<void **>(node + 0x1d0);
    void *scheduler = *reinterpret_cast<void **>(node + 0x1c8);
    lift_fcall(0x7b8a04UL, actionManager, self);
    lift_fcall(0x752148UL, scheduler, self);

    std::uintptr_t *it = *reinterpret_cast<std::uintptr_t **>(node + 0x160);
    std::uintptr_t *end = *reinterpret_cast<std::uintptr_t **>(node + 0x168);
    for (; it != end; ++it) {
        void *child = reinterpret_cast<void *>(*it);
        lift_icall(reinterpret_cast<void *>(*reinterpret_cast<std::uintptr_t *>(child) + 0x330), child);
    }
}

static lift_fn_register lift_reg_node_cleanup(0x6fe7a0UL, reinterpret_cast<void *>(&cocos2d_Node_cleanup));

}  // namespace
