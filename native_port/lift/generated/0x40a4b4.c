#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAlpha @ 0x40a4b4

/* ss_Player_setAlpha(int) */

void __thiscall ss_Player_setAlpha(Player *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x1760) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setAlpha(0x30a4b4UL, (void *)static_cast<void (*)(Player *, int)>(&ss_Player_setAlpha));
