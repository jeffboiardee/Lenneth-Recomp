#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpacity @ 0x40a818

/* ss_CustomSprite_setOpacity(unsigned char) */

void __thiscall ss_CustomSprite_setOpacity(CustomSprite *self,uchar param_1)

{
  cocos2d_Node_setOpacity((Node *)self,param_1);
  *(float *)(((unsigned char *)self) + 0x4e4) = (float)param_1 / 255.0;
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_setOpacity(0x30a818UL, (void *)static_cast<void (*)(CustomSprite *, uchar)>(&ss_CustomSprite_setOpacity));
