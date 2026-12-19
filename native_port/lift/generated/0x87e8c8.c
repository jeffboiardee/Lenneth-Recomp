#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// fillVerticesAndIndices @ 0x87e8c8

/* cocos2d_Renderer_fillVerticesAndIndices(cocos2d::TrianglesCommand const*) */

void __thiscall cocos2d_Renderer_fillVerticesAndIndices__0x87e8c8(Renderer *self,TrianglesCommand *param_1)

{
  Renderer *pRVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  
  pRVar1 = (Renderer *)(((unsigned char *)self) + 0x1b0090);
  memcpy(((unsigned char *)self) + (long)*(int *)pRVar1 * 0x18 + 0x78,*(void **)(((unsigned char *)param_1) + 0x38),
         (long)*(int *)(((unsigned char *)param_1) + 0x48) * 0x18);
  iVar2 = *(int *)(((unsigned char *)param_1) + 0x48);
  if (0 < iVar2) {
    lVar4 = 0;
    do {
      lVar3 = lVar4 + *(int *)pRVar1;
      cocos2d_Mat4_transformVector((Mat4 *)(((unsigned char *)param_1) + 0x50),*(float *)(((unsigned char *)self) + lVar3 * 0x18 + 0x78),
                 *(float *)(((unsigned char *)self) + lVar3 * 0x18 + 0x7c),*(float *)(((unsigned char *)self) + lVar3 * 0x18 + 0x80),1.0,
                 (Vec3 *)(((unsigned char *)self) + lVar3 * 0x18 + 0x78));
      iVar2 = *(int *)(((unsigned char *)param_1) + 0x48);
      lVar4 = lVar4 + 1;
    } while (lVar4 < iVar2);
  }
  if (0 < *(int *)(((unsigned char *)param_1) + 0x4c)) {
    lVar3 = *(long *)(((unsigned char *)param_1) + 0x40);
    lVar4 = 0;
    do {
      *(short *)(((unsigned char *)self) + (lVar4 + *(int *)(((unsigned char *)self) + 0x1b0094)) * 2 + 0x180078) =
           *(short *)(lVar3 + lVar4 * 2) + *(short *)pRVar1;
      lVar4 = lVar4 + 1;
    } while (lVar4 < *(int *)(((unsigned char *)param_1) + 0x4c));
    iVar2 = *(int *)(((unsigned char *)param_1) + 0x48);
  }
  *(int *)pRVar1 = *(int *)((unsigned char *)pRVar1) + iVar2;
  *(int *)(((unsigned char *)self) + 0x1b0094) = *(int *)(((unsigned char *)self) + 0x1b0094) + *(int *)(((unsigned char *)param_1) + 0x4c);
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_fillVerticesAndIndices(0x77e8c8UL, (void *)static_cast<void (*)(Renderer *, TrianglesCommand *)>(&cocos2d_Renderer_fillVerticesAndIndices__0x87e8c8));
