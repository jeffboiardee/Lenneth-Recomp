#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// isCompressed @ 0x82feec

/* cocos2d_Image_isCompressed() */

undefined1 __thiscall cocos2d_Image_isCompressed(Image *self)

{
  long lVar1;
  long *plVar2;
  
  lVar1 = (decltype(lVar1))cocos2d_Texture2D_getPixelFormatInfoMap();
  plVar2 = (long *)(*(long **)(lVar1 + 8));
  if (plVar2 != (long *)0x0) {
    do {
      while (*(int *)(((unsigned char *)self) + 0x30) < *(int *)((long)plVar2 + 0x1c)) {
        plVar2 = (long *)*plVar2;
        if (plVar2 == (long *)0x0) goto LAB_0082ff4c;
      }
      if (*(int *)(((unsigned char *)self) + 0x30) <= *(int *)((long)plVar2 + 0x1c)) {
        if (plVar2 != (long *)0x0) {
          return (char)plVar2[6];
        }
        break;
      }
      plVar2 = (long *)plVar2[1];
    } while (plVar2 != (long *)0x0);
  }
LAB_0082ff4c:
                    /* WARNING: Subroutine does not return */
  FUN_003ea158("map::at:  key not found");
}


static lift_fn_register lift_reg_cocos2d_Image_isCompressed(0x72feecUL, (void *)static_cast<undefined1 (*)(Image *)>(&cocos2d_Image_isCompressed));
