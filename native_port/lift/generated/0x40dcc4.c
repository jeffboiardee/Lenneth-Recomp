#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releseReference @ 0x40dcc4

/* ss_CellCache_releseReference() */

void __thiscall ss_CellCache_releseReference(CellCache *self)

{
  byte bVar1;
  long lVar2;
  Director *this_00;
  TextureCache *this_01;
  long lVar3;
  long lVar4;
  void *pvVar5;
  ulong uVar6;
  
  lVar3 = *(long *)(((unsigned char *)self) + 0x38);
  if (lVar3 != *(long *)(((unsigned char *)self) + 0x30)) {
    uVar6 = 0;
    lVar2 = *(long *)(((unsigned char *)self) + 0x30);
    lVar4 = lVar3;
    do {
      lVar3 = lVar2;
      pvVar5 = *(void **)(lVar3 + uVar6 * 8);
      if (*(long *)((long)pvVar5 + 8) == 0) {
        if (pvVar5 != (void *)0x0) {
          bVar1 = *(byte *)((long)pvVar5 + 0x20);
          goto joined_r0x0040dd44;
        }
      }
      else {
        this_00 = (Director *)cocos2d_Director_getInstance();
        this_01 = (TextureCache *)cocos2d_Director_getTextureCache(this_00);
        cocos2d_TextureCache_removeTexture(this_01,*(Texture2D **)((long)pvVar5 + 8));
        *(undefined8 *)((long)pvVar5 + 8) = 0;
        bVar1 = *(byte *)((long)pvVar5 + 0x20);
joined_r0x0040dd44:
        if ((bVar1 & 1) != 0) {
          lift_delete(*(void **)((long)pvVar5 + 0x30));
        }
        lift_delete(pvVar5);
        lVar3 = *(long *)(((unsigned char *)self) + 0x30);
        lVar4 = *(long *)(((unsigned char *)self) + 0x38);
      }
      uVar6 = uVar6 + 1;
      lVar2 = lVar3;
    } while (uVar6 < (ulong)(lVar4 - lVar3 >> 3));
  }
  *(long *)(((unsigned char *)self) + 0x38) = lVar3;
  return;
}


static lift_fn_register lift_reg_ss_CellCache_releseReference(0x30dcc4UL, (void *)static_cast<void (*)(CellCache *)>(&ss_CellCache_releseReference));
