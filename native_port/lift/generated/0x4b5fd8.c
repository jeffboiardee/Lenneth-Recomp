#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// calcMaxScrollVal @ 0x4b5fd8

/* LoopScrollAttachment_calcMaxScrollVal(int, int, int, float, float, float, float) */

void __thiscall
LoopScrollAttachment_calcMaxScrollVal(LoopScrollAttachment *self,int param_1,int param_2,int param_3,float param_4,
          float param_5,float param_6,float param_7)

{
  int iVar1;
  int iVar2;
  long lVar3;
  uint uVar4;
  long lVar5;
  float fVar6;
  float fVar7;
  
  *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x0;
  *(int *)(((unsigned char *)self) + 0x30) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x34) = 0;
  iVar1 = -1;
  do {
    iVar2 = iVar1;
    param_1 = param_1 - *(int *)(((unsigned char *)self) + 0x24);
    iVar1 = iVar2 + 1;
  } while (0 < param_1);
  *(int *)(((unsigned char *)self) + 0x34) = iVar2 + 2;
  if (*(long **)(((unsigned char *)self) + 0x10) == *(long **)(((unsigned char *)self) + 8)) {
                    /* WARNING: Subroutine does not return */
    FUN_003ea158("vector");
  }
  lVar5 = **(long **)(((unsigned char *)self) + 8);
  lVar3 = *(long *)self;
  uVar4 = (uint)(((float)iVar1 * param_7 +
                 ABS(*(float *)(lVar5 + 0x80) - *(float *)(lVar5 + 0x74)) * 0.5) -
                (((float)param_3 * 0.5 + (float)param_2) - param_5));
  uVar4 = uVar4 & ((int)uVar4 >> 0x1f ^ 0xffffffffU);
  *(uint *)(((unsigned char *)self) + 0x38) = uVar4;
  if (*(FSprite **)(lVar3 + 0x20) != (FSprite *)0x0) {
    fVar7 = *(float *)(lVar3 + 200);
    fVar6 = *(float *)(((unsigned char *)self) + 0x8c) + (float)(int)uVar4;
    *(float *)(lVar3 + 0xac) = fVar6;
    FSprite_setScale(*(FSprite **)(lVar3 + 0x20),1.0,
                      (fVar7 * (fVar7 / (fVar6 + fVar7)) * 0.9) / 12.0);
    ScrollModule_setScrollBarPos(*(ScrollModule **)self,*(float *)(((unsigned char *)self) + 0x50));
  }
  *(float *)(((unsigned char *)self) + 0x5c) = param_4;
  *(float *)(((unsigned char *)self) + 0x60) = param_5;
  *(float *)(((unsigned char *)self) + 100) = param_6;
  *(float *)(((unsigned char *)self) + 0x68) = param_7;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x3c) = 0x1;
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_calcMaxScrollVal(0x3b5fd8UL, (void *)static_cast<void (*)(LoopScrollAttachment *, int, int, int, float, float, float, float)>(&LoopScrollAttachment_calcMaxScrollVal));
