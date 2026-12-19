#include "native_port/lift/fn_table.h"

// TEMPORARY stub for VirtualPad::update() (ELF 0x3d6198). It skips the touch/pad state machine and
// xpPadUpdateData/VSyncProc, so touch input is ignored. Replace with a faithful port of update and
// touch_update (ELF 0x3d6210) before claiming input support.
namespace {

void virtual_pad_update_stub(void *) {}

lift_fn_register lift_reg_virtual_pad_update_stub(0x3d6198UL, reinterpret_cast<void *>(&virtual_pad_update_stub));

}  // namespace
