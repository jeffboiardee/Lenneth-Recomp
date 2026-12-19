#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// processRenderCommand @ 0x87dbb4

/* cocos2d_Renderer_processRenderCommand(cocos2d::RenderCommand*) */

void __thiscall cocos2d_Renderer_processRenderCommand__0x87dbb4(Renderer *self,RenderCommand *param_1)

{
  Renderer *pRVar1;
  undefined8 *puVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  RenderCommand *local_40;
  long local_38;
  
  lVar3 = tpidr_el0;
  local_38 = *(long *)(lVar3 + 0x28);
  switch(*(undefined4 *)(((unsigned char *)param_1) + 8)) {
  case 2:
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    cocos2d_CustomCommand_execute((CustomCommand *)param_1);
    break;
  case 3:
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    cocos2d_BatchCommand_execute((BatchCommand *)param_1);
    break;
  case 4:
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    cocos2d_Renderer_visitRenderQueue(self,(RenderQueue *)
                          (*(long *)(((unsigned char *)self) + 0x40) + (long)*(int *)(((unsigned char *)param_1) + 0x18) * 0x80));
    break;
  case 5:
    cocos2d_Renderer_drawBatchedTriangles(self);
    if ((((unsigned char *)param_1)[0x11] == (unsigned char)0x0) &&
       (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0)) {
      iVar4 = cocos2d_MeshCommand_getMaterialID(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      iVar5 = cocos2d_MeshCommand_getMaterialID((MeshCommand *)param_1);
      if (iVar4 == iVar5) {
        cocos2d_MeshCommand_batchDraw((MeshCommand *)param_1);
        break;
      }
    }
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    if (((unsigned char *)param_1)[0x11] == (unsigned char)0x0) {
      cocos2d_MeshCommand_preBatchDraw((MeshCommand *)param_1);
      cocos2d_MeshCommand_batchDraw((MeshCommand *)param_1);
      *(RenderCommand **)(((unsigned char *)self) + 0x58) = param_1;
    }
    else {
      cocos2d_MeshCommand_execute((MeshCommand *)param_1);
    }
    break;
  case 6:
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    cocos2d_PrimitiveCommand_execute((PrimitiveCommand *)param_1);
    break;
  case 7:
    pRVar1 = (Renderer *)(((unsigned char *)self) + 0x1b0090);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
    local_40 = (RenderCommand *)(param_1);
    if ((0x10000 < (long)*(int *)(((unsigned char *)param_1) + 0x48) + (long)*(int *)pRVar1) ||
       (0x18000 < (long)*(int *)(((unsigned char *)param_1) + 0x4c) + (long)*(int *)(((unsigned char *)self) + 0x1b0094))) {
      cocos2d_Renderer_drawBatchedTriangles(self);
    }
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x68));
    if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x70)) {
      lift_vector_push_back<cocos2d::TrianglesCommand*>((void
                  *)(((unsigned char *)self) + 0x60),(TrianglesCommand **)&local_40);
    }
    else {
      *puVar2 = (undefined8)(param_1);
      *(undefined8 **)(((unsigned char *)self) + 0x68) = puVar2 + 1;
    }
    *(int *)(((unsigned char *)self) + 0x1b0094) = *(int *)(((unsigned char *)self) + 0x1b0094) + *(int *)(((unsigned char *)local_40) + 0x4c);
    *(int *)pRVar1 = *(int *)((unsigned char *)pRVar1) + *(int *)(((unsigned char *)local_40) + 0x48);
  }
  if (*(long *)(lVar3 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_processRenderCommand(0x77dbb4UL, (void *)static_cast<void (*)(Renderer *, RenderCommand *)>(&cocos2d_Renderer_processRenderCommand__0x87dbb4));
