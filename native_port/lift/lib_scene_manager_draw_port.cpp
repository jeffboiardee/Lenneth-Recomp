#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Lib_SceneManager::draw (Ghidra 0x3e111c, vaddr 0x2e111c). The ELF body is a single tail-jump through
// a JUMP_SLOT to cocos2d::Node::draw (vaddr 0x700eec), so this forwards the call to that port.

namespace {

void lib_scene_manager_draw(void *self, void *renderer, const void *mat, unsigned int flags) {
    lift_fcall(0x700eecUL, self, renderer, mat, flags);
}

static lift_fn_register lift_reg_lib_scene_manager_draw(0x2e111cUL, reinterpret_cast<void *>(&lib_scene_manager_draw));

}  // namespace
