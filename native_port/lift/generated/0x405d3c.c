#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLoop @ 0x405d3c

/* ss_Player_getLoop() const */

undefined4 __thiscall ss_Player_getLoop(Player *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x54c);
}


static lift_fn_register lift_reg_ss_Player_getLoop(0x305d3cUL, (void *)static_cast<undefined4 (*)(Player *)>(&ss_Player_getLoop));
