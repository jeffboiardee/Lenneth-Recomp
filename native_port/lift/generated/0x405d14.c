#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFrameNo @ 0x405d14

/* ss_Player_getFrameNo() const */

int __thiscall ss_Player_getFrameNo(Player *self)

{
  return (int)*(float *)(((unsigned char *)self) + 0x544);
}


static lift_fn_register lift_reg_ss_Player_getFrameNo(0x305d14UL, (void *)static_cast<int (*)(Player *)>(&ss_Player_getFrameNo));
