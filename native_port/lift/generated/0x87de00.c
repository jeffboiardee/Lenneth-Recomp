#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawBatchedTriangles @ 0x87de00

/* cocos2d_Renderer_drawBatchedTriangles() */

void __thiscall cocos2d_Renderer_drawBatchedTriangles__0x87de00(Renderer *self)

{
  long lVar1;
  int iVar2;
  unsigned char TVar3;
  bool bVar4;
  void *pvVar5;
  Configuration *this_00;
  ulong uVar6;
  TrianglesCommand *pTVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  ulong uVar11;
  long *plVar12;
  long lVar13;
  
  if (*(long *)(((unsigned char *)self) + 0x60) != *(long *)(((unsigned char *)self) + 0x68)) {
    *(undefined8 *)(((unsigned char *)self) + 0x1b0090) = 0;
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1b0088) + 10) = 0;
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1b0088) + 8) = 0;
    **(undefined8 **)(((unsigned char *)self) + 0x1b0088) = 0;
    plVar12 = (long *)(*(long **)(((unsigned char *)self) + 0x60));
    if (plVar12 == *(long **)(((unsigned char *)self) + 0x68)) {
      uVar11 = 0;
    }
    else {
      uVar11 = 0;
      bVar4 = true;
      iVar9 = -1;
      do {
        pTVar7 = (TrianglesCommand *)*plVar12;
        iVar2 = *(int *)(((unsigned char *)pTVar7) + 0x18);
        TVar3 = ((unsigned char *)pTVar7)[0x11];
        cocos2d_Renderer_fillVerticesAndIndices(self,pTVar7);
        iVar10 = (int)uVar11;
        if (((bool)(iVar9 != iVar2 & (bVar4 ^ 1U))) || (TVar3 != (unsigned char)0x0)) {
          if (bVar4) {
            uVar6 = (ulong)iVar10;
          }
          else {
            lVar13 = *(long *)(((unsigned char *)self) + 0x1b0088) + (long)iVar10 * 0x10;
            uVar6 = (long)iVar10 + 1;
            uVar11 = uVar6 & 0xffffffff;
            *(short *)(*(long *)(((unsigned char *)self) + 0x1b0088) + uVar6 * 0x10 + 10) =
                 *(short *)(lVar13 + 8) + *(short *)(lVar13 + 10);
          }
          if (TVar3 != (unsigned char)0x0) {
            iVar2 = -1;
          }
          *(long *)(*(long *)(((unsigned char *)self) + 0x1b0088) + uVar6 * 0x10) = *plVar12;
          *(short *)(*(long *)(((unsigned char *)self) + 0x1b0088) + uVar6 * 0x10 + 8) =
               (short)*(undefined4 *)(*plVar12 + 0x4c);
          iVar9 = iVar2;
        }
        else {
          if ((!bVar4) &&
             (*(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x1b0088) +
                                (-(uVar11 >> 0x1f) & 0xfffffff000000000 | uVar11 << 4)) + 0x18) !=
              *(int *)(*plVar12 + 0x18))) {
            __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                                "jni/../../../cocos2d/cocos/./renderer/CCRenderer.cpp",
                                "drawBatchedTriangles",0x2fc);
          }
          lVar13 = *(long *)(((unsigned char *)self) + 0x1b0088) + (long)iVar10 * 0x10;
          *(short *)(lVar13 + 8) = *(short *)(lVar13 + 8) + *(short *)(*plVar12 + 0x4c);
          *(long *)(*(long *)(((unsigned char *)self) + 0x1b0088) + (long)iVar10 * 0x10) = *plVar12;
          iVar9 = iVar2;
        }
        if (*(int *)(((unsigned char *)self) + 0x1b0084) <= (int)uVar11 + 1) {
          uVar8 = (uint)((double)*(int *)(((unsigned char *)self) + 0x1b0084) * 1.4);
          *(uint *)(((unsigned char *)self) + 0x1b0084) = uVar8;
          pvVar5 = realloc(*(void **)(((unsigned char *)self) + 0x1b0088),
                           -(ulong)(uVar8 >> 0x1f) & 0xfffffff000000000 | (ulong)uVar8 << 4);
          *(void **)(((unsigned char *)self) + 0x1b0088) = pvVar5;
        }
        plVar12 = (long *)(plVar12 + 1);
        bVar4 = false;
      } while (plVar12 != *(long **)(((unsigned char *)self) + 0x68));
    }
    this_00 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar6 = (decltype(uVar6))cocos2d_Configuration_supportsShareableVAO();
    if (((uVar6 & 1) == 0) || (uVar6 = (decltype(uVar6))cocos2d_Configuration_supportsMapBuffer(this_00), (uVar6 & 1) == 0))
    {
      glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1b007c));
      glBufferData(0x8892,(long)*(int *)(((unsigned char *)self) + 0x1b0090) * 0x18,((unsigned char *)self) + 0x78,0x88e8);
      cocos2d_GL_enableVertexAttribs(7);
      glVertexAttribPointer(0,3,0x1406,0,0x18,0);
      glVertexAttribPointer(1,4,0x1401,1,0x18,0xc);
      glVertexAttribPointer(2,2,0x1406,0,0x18,0x10);
    }
    else {
      cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0x1b0078));
      glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1b007c));
      glBufferData(0x8892,(long)*(int *)(((unsigned char *)self) + 0x1b0090) * 0x18,0,0x88e4);
      pvVar5 = (void *)glMapBufferOES(0x8892,0x88b9);
      memcpy(pvVar5,((unsigned char *)self) + 0x78,(long)*(int *)(((unsigned char *)self) + 0x1b0090) * 0x18);
      glUnmapBufferOES(0x8892);
      glBindBuffer(0x8892,0);
    }
    glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x1b0080));
    glBufferData(0x8893,(long)*(int *)(((unsigned char *)self) + 0x1b0094) << 1,((unsigned char *)self) + 0x180078,0x88e4);
    if (-1 < (int)uVar11) {
      lVar13 = 0;
      uVar11 = (ulong)((int)uVar11 + 1);
      pTVar7 = (TrianglesCommand *)**(long **)(((unsigned char *)self) + 0x1b0088);
      while( true ) {
        if (pTVar7 == (TrianglesCommand *)0x0) {
          __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                              "jni/../../../cocos2d/cocos/./renderer/CCRenderer.cpp",
                              "drawBatchedTriangles",0x352);
          pTVar7 = (TrianglesCommand *)(*(TrianglesCommand **)(*(long *)(((unsigned char *)self) + 0x1b0088) + lVar13));
        }
        cocos2d_TrianglesCommand_useMaterial(pTVar7);
        glDrawElements(4,*(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1b0088) + lVar13 + 8),0x1403,
                       (ulong)*(ushort *)(*(long *)(((unsigned char *)self) + 0x1b0088) + lVar13 + 10) << 1);
        uVar11 = uVar11 - 1;
        lVar1 = *(long *)(((unsigned char *)self) + 0x1b0088) + lVar13;
        *(long *)(((unsigned char *)self) + 0x1b00a0) = *(long *)(((unsigned char *)self) + 0x1b00a0) + 1;
        lVar13 = lVar13 + 0x10;
        *(ulong *)(((unsigned char *)self) + 0x1b00a8) = *(long *)(((unsigned char *)self) + 0x1b00a8) + (ulong)*(ushort *)(lVar1 + 8);
        if (uVar11 == 0) break;
        pTVar7 = (TrianglesCommand *)(*(TrianglesCommand **)(*(long *)(((unsigned char *)self) + 0x1b0088) + lVar13));
      }
    }
    cocos2d_Configuration_getInstance();
    uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsShareableVAO();
    if ((uVar11 & 1) == 0) {
      glBindBuffer(0x8892,0);
      glBindBuffer(0x8893,0);
    }
    else {
      cocos2d_GL_bindVAO(0);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x68) = *(undefined8 *)(((unsigned char *)self) + 0x60);
    *(undefined8 *)(((unsigned char *)self) + 0x1b0090) = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_drawBatchedTriangles(0x77de00UL, (void *)static_cast<void (*)(Renderer *)>(&cocos2d_Renderer_drawBatchedTriangles__0x87de00));
