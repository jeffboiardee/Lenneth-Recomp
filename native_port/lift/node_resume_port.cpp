#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/libcxx_hash.h"

// Port of Node::resume() (Ghidra 0x701a2c): Scheduler::resumeTarget (0x7522f8), ActionManager::resumeTarget
// (0x7b817c, ported here as the mirror of pauseTarget in node_pause_port.cpp) and
// EventDispatcher::resumeEventListenersForTarget(this, false) (0x7415c0, event_dispatcher_core_port.cpp).
// Node::onEnter calls this; it is what un-pauses scene-graph listeners added before the node was running.

namespace {

constexpr unsigned long kScheduler = 0x1c8;
constexpr unsigned long kActionManager = 0x1d0;
constexpr unsigned long kEventDispatcher = 0x1d8;

void *field(Node *self, unsigned long off) {
    return *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(self) + off);
}

// ActionManager::resumeTarget: clears the paused byte (+0x21) of the target's element in the uthash at +0x10.
void resume_action_manager_target(ActionManager *self, void *target) {
    void *hash = *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(self) + 0x10);
    if (hash == nullptr) {
        return;
    }
    unsigned char *entry = find_ptr_entry(*reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(hash) + 0x28),
                                          target, 0x50, 0x58, 0x48);
    if (entry != nullptr) {
        entry[0x21] = 0;
    }
}

void cocos2d_Node_resume(Node *self) {
    if (void *scheduler = field(self, kScheduler)) {
        lift_fcall(0x7522f8UL, scheduler, self);
    }
    if (void *actions = field(self, kActionManager)) {
        resume_action_manager_target(static_cast<ActionManager *>(actions), self);
    }
    if (void *dispatcher = field(self, kEventDispatcher)) {
        lift_fcall(0x7415c0UL, dispatcher, self, 0);
    }
}

static lift_fn_register lift_reg_node_resume(0x701a2cUL, reinterpret_cast<void *>(&cocos2d_Node_resume));
static lift_fn_register lift_reg_action_manager_resume_target(
    0x7b817cUL, reinterpret_cast<void *>(&resume_action_manager_target));

}  // namespace

// Node::getGlobalZOrder() (ELF 0x2e12a8): returns the float _globalZOrder at +0x15c in s0. The generated body
// (0x3e12a8) returned it as undefined4, i.e. in w0, so float callers (the event dispatcher's scene-graph sort, the
// scene dump) read garbage.
namespace {
float node_get_global_z_order(const unsigned char *self) { return *reinterpret_cast<const float *>(self + 0x15c); }
}  // namespace
static lift_fn_register lift_reg_node_get_global_z_order(0x2e12a8UL,
                                                         reinterpret_cast<void *>(&node_get_global_z_order));
