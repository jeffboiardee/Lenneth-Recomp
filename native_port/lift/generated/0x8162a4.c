#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSkewY @ 0x8162a4

/* cocos2d_Sprite_setSkewY(float) */

void __thiscall cocos2d_Sprite_setSkewY(Sprite *self,float param_1)

{
  cocos2d_Node_setSkewY((Node *)self,param_1);
  if (((unsigned char *)self)[0x2e1] == (unsigned char)0x0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x2e1) = 0x1;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5a0), self,1);
    if (*(long *)(((unsigned char *)self) + 0x160) != *(long *)(((unsigned char *)self) + 0x168)) {
                    /* WARNING: Could not recover jumptable at 0x0081630c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x610), self,1);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setSkewY(0x7162a4UL, (void *)static_cast<void (*)(Sprite *, float)>(&cocos2d_Sprite_setSkewY));
