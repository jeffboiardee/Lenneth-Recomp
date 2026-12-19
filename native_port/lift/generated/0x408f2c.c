#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGlobalZOrder @ 0x408f2c

/* ss_Player_setGlobalZOrder(float) */

void __thiscall ss_Player_setGlobalZOrder(Player *self,float param_1)

{
  undefined8 *puVar1;
  long *plVar2;
  undefined8 *puVar3;
  undefined4 in_register_00005004;
  
  if (*(float *)(((unsigned char *)self) + 0x15c) != param_1) {
    cocos2d_Node_setGlobalZOrder((Node *)self,param_1);
    plVar2 = (long *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x230), self);
    puVar1 = (undefined8 *)plVar2[1];
    for (puVar3 = (undefined8 *)*plVar2; puVar3 != puVar1; puVar3 = puVar3 + 1) {
      lift_icall((void *)(*(long *)*puVar3 + 0x40), CONCAT44(in_register_00005004,param_1));
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setGlobalZOrder(0x308f2cUL, (void *)static_cast<void (*)(Player *, float)>(&ss_Player_setGlobalZOrder));
