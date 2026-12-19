#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// use @ 0x8ee9fc

/* cocos2d_VertexData_use() */

void __thiscall cocos2d_VertexData_use(VertexData *self)

{
  VertexData *pVVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  unsigned char VVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  VertexData *pVVar10;
  VertexData *pVVar11;
  VertexData *pVVar12;
  long lVar13;
  VertexBuffer *this_00;
  int iVar14;
  
  pVVar1 = (VertexData *)(((unsigned char *)self) + 0x18);
  if (*(VertexData **)(((unsigned char *)self) + 0x10) == pVVar1) {
    uVar7 = 0;
  }
  else {
    uVar7 = 0;
    pVVar11 = (VertexData *)(*(VertexData **)(((unsigned char *)self) + 0x10));
    do {
      uVar7 = 1 << (ulong)(*(uint *)(((unsigned char *)pVVar11) + 0x38) & 0x1f) | uVar7;
      pVVar10 = (VertexData *)(*(VertexData **)(((unsigned char *)pVVar11) + 8));
      if (*(VertexData **)(((unsigned char *)pVVar11) + 8) == (VertexData *)0x0) {
        pVVar10 = (VertexData *)(((unsigned char *)pVVar11) + 0x10);
        pVVar12 = (VertexData *)(*(VertexData **)pVVar10);
        if (*(VertexData **)pVVar12 != pVVar11) {
          do {
            lVar13 = *(long *)pVVar10;
            pVVar10 = (VertexData *)(lVar13 + 0x10);
            pVVar12 = (VertexData *)(*(VertexData **)pVVar10);
          } while (*(long *)pVVar12 != lVar13);
        }
      }
      else {
        do {
          pVVar12 = (VertexData *)(pVVar10);
          pVVar10 = (VertexData *)(*(VertexData **)pVVar12);
        } while (*(VertexData **)pVVar12 != (VertexData *)0x0);
      }
      pVVar11 = (VertexData *)(pVVar12);
    } while (pVVar12 != pVVar1);
  }
  cocos2d_GL_enableVertexAttribs(uVar7);
  if (*(VertexData **)(((unsigned char *)self) + 0x10) != pVVar1) {
    iVar14 = -1;
    pVVar11 = (VertexData *)(*(VertexData **)(((unsigned char *)self) + 0x10));
    do {
      this_00 = (VertexBuffer *)(*(VertexBuffer **)(((unsigned char *)pVVar11) + 0x28));
      VVar6 = ((unsigned char *)pVVar11)[0x30];
      uVar2 = *(undefined4 *)(((unsigned char *)pVVar11) + 0x3c);
      uVar4 = *(undefined4 *)(((unsigned char *)pVVar11) + 0x40);
      iVar3 = *(int *)(((unsigned char *)pVVar11) + 0x34);
      uVar5 = *(undefined4 *)(((unsigned char *)pVVar11) + 0x38);
      iVar8 = cocos2d_VertexBuffer_getVBO(this_00);
      if (iVar8 != iVar14) {
        uVar9 = (decltype(uVar9))cocos2d_VertexBuffer_getVBO(this_00);
        glBindBuffer(0x8892,uVar9);
        iVar14 = iVar8;
      }
      uVar9 = (decltype(uVar9))cocos2d_VertexBuffer_getSizePerVertex(this_00);
      glVertexAttribPointer(uVar5,uVar4,uVar2,(byte)VVar6 & 1,uVar9,(long)iVar3);
      pVVar10 = (VertexData *)(*(VertexData **)(((unsigned char *)pVVar11) + 8));
      if (*(VertexData **)(((unsigned char *)pVVar11) + 8) == (VertexData *)0x0) {
        pVVar10 = (VertexData *)(((unsigned char *)pVVar11) + 0x10);
        pVVar12 = (VertexData *)(*(VertexData **)pVVar10);
        if (*(VertexData **)pVVar12 != pVVar11) {
          do {
            lVar13 = *(long *)pVVar10;
            pVVar10 = (VertexData *)(lVar13 + 0x10);
            pVVar12 = (VertexData *)(*(VertexData **)pVVar10);
          } while (*(long *)pVVar12 != lVar13);
        }
      }
      else {
        do {
          pVVar12 = (VertexData *)(pVVar10);
          pVVar10 = (VertexData *)(*(VertexData **)pVVar12);
        } while (*(VertexData **)pVVar12 != (VertexData *)0x0);
      }
      pVVar11 = (VertexData *)(pVVar12);
    } while (pVVar12 != pVVar1);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_VertexData_use(0x7ee9fcUL, (void *)static_cast<void (*)(VertexData *)>(&cocos2d_VertexData_use));
