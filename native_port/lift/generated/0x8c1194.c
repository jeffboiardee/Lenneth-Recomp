#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x8c1194

/* cocos2d_FontAtlas_reset() */

void __thiscall cocos2d_FontAtlas_reset(FontAtlas *self)

{
  undefined8 *puVar1;
  long lVar2;
  long lVar3;
  long *plVar4;
  void *pvVar5;
  
  for (plVar4 = (long *)(*(long **)(((unsigned char *)self) + 0x20)); plVar4 != (long *)0x0; plVar4 = (long *)*plVar4) {
    cocos2d_Ref_release((Ref *)plVar4[3]);
  }
  if (*(long *)(((unsigned char *)self) + 0x28) != 0) {
    puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x20));
    while (puVar1 != (void *)0x0) {
      pvVar5 = (void *)*puVar1;
      lift_delete(puVar1);
      puVar1 = (undefined8 *)(pvVar5);
    }
    lVar2 = *(long *)(((unsigned char *)self) + 0x18);
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
    if (lVar2 != 0) {
      lVar3 = 0;
      do {
        *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar3 * 8) = 0;
        lVar3 = lVar3 + 1;
      } while (lVar2 != lVar3);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  }
  *(undefined4 *)(((unsigned char *)self) + 0xac) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x8c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
  if (*(long *)(((unsigned char *)self) + 0x50) != 0) {
    puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x48));
    while (puVar1 != (void *)0x0) {
      pvVar5 = (void *)*puVar1;
      lift_delete(puVar1);
      puVar1 = (undefined8 *)(pvVar5);
    }
    lVar2 = *(long *)(((unsigned char *)self) + 0x40);
    *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
    if (lVar2 != 0) {
      lVar3 = 0;
      do {
        *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x38) + lVar3 * 8) = 0;
        lVar3 = lVar3 + 1;
      } while (lVar2 != lVar3);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_FontAtlas_reset(0x7c1194UL, (void *)static_cast<void (*)(FontAtlas *)>(&cocos2d_FontAtlas_reset));
