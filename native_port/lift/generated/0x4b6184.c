#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// autoScrollToTargetIndex @ 0x4b6184

/* LoopScrollAttachment_autoScrollToTargetIndex(int, int, int, float) */

void __thiscall
LoopScrollAttachment_autoScrollToTargetIndex(LoopScrollAttachment *self,int param_1,int param_2,int param_3,float param_4)

{
  int iVar1;
  int iVar2;
  float fVar3;
  
  iVar2 = *(int *)(((unsigned char *)self) + 0x30);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x1;
  *(int *)(((unsigned char *)self) + 0x78) = param_1;
  *(int *)(((unsigned char *)self) + 0x7c) = param_2;
  iVar1 = param_1;
  if (iVar2 <= param_1) {
    iVar1 = iVar2 + -1;
  }
  *(int *)(((unsigned char *)self) + 0x80) = param_3;
  *(undefined4 *)(((unsigned char *)self) + 0x84) = 0;
  if ((iVar1 < 0) || (iVar2 <= param_1)) {
    iVar2 = 0;
    if (-1 < iVar1) {
      iVar2 = iVar1;
    }
    *(int *)(((unsigned char *)self) + 0x78) = iVar2;
  }
  fVar3 = -param_4;
  if (0.0 <= param_4) {
    fVar3 = param_4;
  }
  *(float *)(((unsigned char *)self) + 0x88) = fVar3;
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_autoScrollToTargetIndex(0x3b6184UL, (void *)static_cast<void (*)(LoopScrollAttachment *, int, int, int, float)>(&LoopScrollAttachment_autoScrollToTargetIndex));
