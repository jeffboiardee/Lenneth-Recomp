#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstanceParam @ 0x409a78

/* ss_Player_getInstanceParam(bool*, Instance*) */

void __thiscall ss_Player_getInstanceParam(Player *self,bool *param_1,Instance *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  *param_1 = (bool)((unsigned char *)self)[0x1780];
  uVar2 = *(undefined8 *)(((unsigned char *)self) + 0x178c);
  uVar1 = *(undefined8 *)(((unsigned char *)self) + 0x1784);
  *(undefined4 *)(((unsigned char *)param_2) + 0x10) = *(undefined4 *)(((unsigned char *)self) + 0x1794);
  *(undefined8 *)(((unsigned char *)param_2) + 8) = uVar2;
  *(undefined8 *)param_2 = uVar1;
  return;
}


static lift_fn_register lift_reg_ss_Player_getInstanceParam(0x309a78UL, (void *)static_cast<void (*)(Player *, bool *, Instance *)>(&ss_Player_getInstanceParam));
