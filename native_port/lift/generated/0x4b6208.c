#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceTop @ 0x4b6208

/* LoopScrollAttachment_forceTop() */

void __thiscall LoopScrollAttachment_forceTop(LoopScrollAttachment *self)

{
  bool bVar1;
  long lVar2;
  ulong uVar3;
  int iVar4;
  ulong uVar5;
  int iVar6;
  float fVar7;
  float fVar8;
  
  if (((unsigned char *)self)[0x3c] != (unsigned char)0x0) {
    lVar2 = *(long *)(((unsigned char *)self) + 8);
    if (*(long *)(((unsigned char *)self) + 0x10) != lVar2) {
      iVar6 = 0;
      iVar4 = 0;
      uVar3 = 0;
      uVar5 = 1;
      do {
        CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(lVar2 + uVar3 * 8),
                   *(float *)(((unsigned char *)self) + 0x5c) + *(float *)(((unsigned char *)self) + 100) * (float)iVar4,
                   *(float *)(((unsigned char *)self) + 0x60) + *(float *)(((unsigned char *)self) + 0x68) * (float)iVar6);
        lVar2 = *(long *)(((unsigned char *)self) + 8);
        if (iVar4 < *(int *)(((unsigned char *)self) + 0x24) + -1) {
          iVar4 = iVar4 + 1;
        }
        else {
          iVar6 = iVar6 + 1;
          iVar4 = 0;
        }
        bVar1 = uVar5 < (ulong)(*(long *)(((unsigned char *)self) + 0x10) - lVar2 >> 3);
        uVar3 = uVar5;
        uVar5 = (ulong)((int)uVar5 + 1);
      } while (bVar1);
    }
    lVar2 = *(long *)self;
    *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x58) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x48) = *(undefined4 *)(((unsigned char *)self) + 0x4c);
    if (*(FSprite **)(lVar2 + 0x20) != (FSprite *)0x0) {
      iVar6 = *(int *)(((unsigned char *)self) + 0x38);
      fVar7 = *(float *)(((unsigned char *)self) + 0x8c);
      fVar8 = *(float *)(lVar2 + 200);
      *(float *)(lVar2 + 0xac) = fVar7 + (float)iVar6;
      FSprite_setScale(*(FSprite **)(lVar2 + 0x20),1.0,
                        (fVar8 * (fVar8 / (fVar7 + (float)iVar6 + fVar8)) * 0.9) / 12.0);
      ScrollModule_setScrollBarPos(*(ScrollModule **)self,*(float *)(((unsigned char *)self) + 0x50));
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_forceTop(0x3b6208UL, (void *)static_cast<void (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_forceTop));
