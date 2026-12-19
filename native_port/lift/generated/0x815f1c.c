#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setReorderChildDirtyRecursively @ 0x815f1c

/* cocos2d_Sprite_setReorderChildDirtyRecursively() */

void __thiscall cocos2d_Sprite_setReorderChildDirtyRecursively(Sprite *self)

{
  long *plVar1;
  
  if (((unsigned char *)self)[0x1e3] == (unsigned char)0x0) {
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x178));
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1e3) = 0x1;
    for (; (plVar1 != (long *)0x0 && (plVar1 != *(long **)(((unsigned char *)self) + 0x2d8)));
        plVar1 = (long *)lift_icall((void *)(*plVar1 + 0x250), plVar1)) {
      lift_icall((void *)(*plVar1 + 0x608), plVar1);
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setReorderChildDirtyRecursively(0x715f1cUL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_setReorderChildDirtyRecursively));
