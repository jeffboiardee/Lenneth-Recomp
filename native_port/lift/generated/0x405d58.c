#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearLoopCount @ 0x405d58

/* ss_Player_clearLoopCount() */

void __thiscall ss_Player_clearLoopCount(Player *self)

{
  *(undefined4 *)(((unsigned char *)self) + 0x550) = 0;
  return;
}


static lift_fn_register lift_reg_ss_Player_clearLoopCount(0x305d58UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_clearLoopCount));
