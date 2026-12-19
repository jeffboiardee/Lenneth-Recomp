#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::ActionManager::removeAllActionsFromTarget (ELF 0x7b8a04).
// An empty _targets head (+0x10) returns immediately, as the original does. A populated head needs the
// hash lookup and deleteHashElement (ELF 0x7b7de0), which are not ported yet, so it aborts instead.

// cocos2d::ActionManager::removeAllActionsFromTarget(Node*), ELF 0x7b8a04.
void cocos2d_ActionManager_removeAllActionsFromTarget(void *self, void *target) {
    if (target == nullptr) {
        return;
    }
    if (*reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x10) == nullptr) {
        return;
    }
    std::fprintf(stderr,
                 "lift: ActionManager _targets is populated (ELF 0x7b8a04); its port is not written yet\n");
    std::abort();
}

static lift_fn_register lift_reg_action_manager_remove_all(
    0x7b8a04UL, reinterpret_cast<void *>(&cocos2d_ActionManager_removeAllActionsFromTarget));
