#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setColor @ 0x409aa0

/* ss_Player_setColor(int, int, int) */

void __thiscall ss_Player_setColor(Player *self,int param_1,int param_2,int param_3)

{
  *(int *)(((unsigned char *)self) + 0x1774) = param_1;
  *(int *)(((unsigned char *)self) + 0x1778) = param_2;
  *(int *)(((unsigned char *)self) + 0x177c) = param_3;
  return;
}


static lift_fn_register lift_reg_ss_Player_setColor(0x309aa0UL, (void *)static_cast<void (*)(Player *, int, int, int)>(&ss_Player_setColor));
