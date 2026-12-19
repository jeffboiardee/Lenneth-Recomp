#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLoopCount @ 0x405d50

/* ss_Player_getLoopCount() const */

undefined4 __thiscall ss_Player_getLoopCount(Player *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x550);
}


static lift_fn_register lift_reg_ss_Player_getLoopCount(0x305d50UL, (void *)static_cast<undefined4 (*)(Player *)>(&ss_Player_getLoopCount));
