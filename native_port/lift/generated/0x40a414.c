#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setColorBlendFunc @ 0x40a414

/* ss_CustomSprite_setColorBlendFunc(int) */

void __thiscall ss_CustomSprite_setColorBlendFunc(CustomSprite *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x4ec) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_setColorBlendFunc(0x30a414UL, (void *)static_cast<void (*)(CustomSprite *, int)>(&ss_CustomSprite_setColorBlendFunc));
