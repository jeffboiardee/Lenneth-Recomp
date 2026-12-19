#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOrder @ 0x4a8f28

/* FSprite_setOrder(unsigned int) */

void __thiscall FSprite_setOrder(FSprite *self,uint param_1)

{
  if (*(long *)self == 0) {
    return;
  }
  *(uint *)(((unsigned char *)self) + 0x10) = param_1;
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 8) + 0x298), *(long **)(((unsigned char *)self) + 8),*(long *)self,param_1);
  cocos2d_Node_scheduleUpdate(*(Node **)(((unsigned char *)self) + 8));
  cocos2d_Node_scheduleUpdate(*(Node **)self);
  return;
}


static lift_fn_register lift_reg_FSprite_setOrder(0x3a8f28UL, (void *)static_cast<void (*)(FSprite *, uint)>(&FSprite_setOrder));
