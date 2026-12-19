#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEndFrame @ 0x406a00

/* ss_Player_setEndFrame(int) */

void __thiscall ss_Player_setEndFrame(Player *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x17c4) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setEndFrame(0x306a00UL, (void *)static_cast<void (*)(Player *, int)>(&ss_Player_setEndFrame));
