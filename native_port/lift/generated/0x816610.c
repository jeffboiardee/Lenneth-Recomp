#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFlippedX @ 0x816610

/* cocos2d_Sprite_setFlippedX(bool) */

void __thiscall cocos2d_Sprite_setFlippedX(Sprite *self,bool param_1)

{
  long lVar1;
  long lVar2;
  
  if (((unsigned char *)self)[0x4b1] != (unsigned char)param_1) {
    ((unsigned char *)self)[0x4b1] = (unsigned char)param_1;
    if (0 < *(int *)(((unsigned char *)self) + 0x4a0)) {
      lVar1 = 0;
      lVar2 = 0;
      do {
        lVar2 = lVar2 + 1;
        *(float *)(*(long *)(((unsigned char *)self) + 0x490) + lVar1) =
             *(float *)(((unsigned char *)self) + 0x68) - *(float *)(*(long *)(((unsigned char *)self) + 0x490) + lVar1);
        lVar1 = lVar1 + 0x18;
      } while (lVar2 < *(int *)(((unsigned char *)self) + 0x4a0));
    }
    if (*(long *)(((unsigned char *)self) + 0x2c8) != 0) {
                    /* WARNING: Could not recover jumptable at 0x00816674. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5a0), self,1);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setFlippedX(0x716610UL, (void *)static_cast<void (*)(Sprite *, bool)>(&cocos2d_Sprite_setFlippedX));
