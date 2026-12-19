#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"

// Minimal stub for VirtualPad::setDispCtrl(bool) (vaddr 0x3d5a14), called from
// TitleScene::TitleScene() (and presumably other scenes) to toggle the on-screen touch-pad
// display. The real implementation (analysis/titlescene_decomp/0x4d5a14.c) dereferences a
// StInfoSSAE* sprite handle at this+0xc0 that is only populated once VirtualPad::setPadMode()
// actually builds the touch-button sprites (CSSBPManager/CSprSSBP/Lib_TouchButton, none of
// which are lifted yet) -- at TitleScene construction time that field is still null (zeroed by
// the Meyers-singleton static init), so calling the real body here would dereference a null
// StInfoSSAE* and crash. This ties into the touch-to-controller UI remapping work the user
// wants done later anyway, so the whole function is stubbed as a no-op until the SpriteStudio
// touch-button layer is brought up and the controller-friendly navigation replaces it.

namespace {

void virtual_pad_set_disp_ctrl_port(void * /*this_*/, bool /*param_1*/) {}

}  // namespace

static lift_fn_register lift_reg_VirtualPad_setDispCtrl(
    0x3d5a14UL, (void *)static_cast<void (*)(void *, bool)>(&virtual_pad_set_disp_ctrl_port));
