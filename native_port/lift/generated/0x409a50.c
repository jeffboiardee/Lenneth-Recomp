#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setInstanceParam @ 0x409a50

/* ss_Player_setInstanceParam(bool, ss::Instance) */

void __thiscall ss_Player_setInstanceParam(Player *self,byte param_1,undefined8 *param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  ((unsigned char *)self)[0x1780] = (unsigned char)(param_1 & 1);
  uVar2 = param_3[1];
  uVar1 = *param_3;
  *(undefined4 *)(((unsigned char *)self) + 0x1794) = *(undefined4 *)(param_3 + 2);
  *(undefined8 *)(((unsigned char *)self) + 0x178c) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x1784) = uVar1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setInstanceParam(0x309a50UL, (void *)static_cast<void (*)(Player *, byte, undefined8 *)>(&ss_Player_setInstanceParam));
