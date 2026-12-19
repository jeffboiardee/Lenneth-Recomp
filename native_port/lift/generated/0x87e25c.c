#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visitRenderQueue @ 0x87e25c

/* cocos2d_Renderer_visitRenderQueue(cocos2d::RenderQueue&) */

void __thiscall cocos2d_Renderer_visitRenderQueue__0x87e25c(Renderer *self,RenderQueue *param_1)

{
  unsigned char RVar1;
  bool bVar2;
  undefined *puVar3;
  char cVar4;
  undefined8 *puVar5;
  
  cVar4 = glIsEnabled(0xb71);
  ((unsigned char *)param_1)[0x79] = (unsigned char)(cVar4 != '\0');
  cVar4 = glIsEnabled(0xb44);
  ((unsigned char *)param_1)[0x78] = (unsigned char)(cVar4 != '\0');
  glGetBooleanv(0xb72,((unsigned char *)param_1) + 0x7a);
  puVar3 = (decltype(puVar3))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  if (*(long *)(((unsigned char *)param_1) + 8) != *(long *)param_1) {
    RVar1 = ((unsigned char *)self)[0x1b00b1];
    if (RVar1 == (unsigned char)0x0) {
      glDisable(0xb71);
    }
    else {
      glEnable(0xb71);
    }
    bVar2 = RVar1 != (unsigned char)0x0;
    glDepthMask(bVar2);
    glEnable(0xbe2);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)puVar3,true);
    glDisable(0xb44);
    cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)puVar3,false);
    for (puVar5 = (undefined8 *)(*(undefined8 **)param_1); puVar5 != *(undefined8 **)(((unsigned char *)param_1) + 8);
        puVar5 = puVar5 + 1) {
      cocos2d_Renderer_processRenderCommand(self,(RenderCommand *)*puVar5);
    }
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
  }
  if (*(long *)(((unsigned char *)param_1) + 0x20) != *(long *)(((unsigned char *)param_1) + 0x18)) {
    glEnable(0xb71);
    glDepthMask(1);
    glDisable(0xbe2);
    glEnable(0xb44);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar3,true);
    cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar3,true);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)puVar3,false);
    cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)puVar3,true);
    for (puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 0x18)); puVar5 != *(undefined8 **)(((unsigned char *)param_1) + 0x20);
        puVar5 = puVar5 + 1) {
      cocos2d_Renderer_processRenderCommand(self,(RenderCommand *)*puVar5);
    }
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
  }
  if (*(long *)(((unsigned char *)param_1) + 0x38) != *(long *)(((unsigned char *)param_1) + 0x30)) {
    glEnable(0xb71);
    glDepthMask(0);
    glEnable(0xbe2);
    glEnable(0xb44);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar3,true);
    cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar3,false);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)puVar3,true);
    cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)puVar3,true);
    for (puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 0x30)); puVar5 != *(undefined8 **)(((unsigned char *)param_1) + 0x38);
        puVar5 = puVar5 + 1) {
      cocos2d_Renderer_processRenderCommand(self,(RenderCommand *)*puVar5);
    }
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
  }
  if (*(long *)(((unsigned char *)param_1) + 0x50) != *(long *)(((unsigned char *)param_1) + 0x48)) {
    RVar1 = ((unsigned char *)self)[0x1b00b1];
    if (RVar1 == (unsigned char)0x0) {
      glDisable(0xb71);
    }
    else {
      glEnable(0xb71);
    }
    bVar2 = RVar1 != (unsigned char)0x0;
    glDepthMask(bVar2);
    glEnable(0xbe2);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)puVar3,true);
    glDisable(0xb44);
    cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)puVar3,false);
    for (puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 0x48)); puVar5 != *(undefined8 **)(((unsigned char *)param_1) + 0x50);
        puVar5 = puVar5 + 1) {
      cocos2d_Renderer_processRenderCommand(self,(RenderCommand *)*puVar5);
    }
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
  }
  if (*(long *)(((unsigned char *)param_1) + 0x68) != *(long *)(((unsigned char *)param_1) + 0x60)) {
    RVar1 = ((unsigned char *)self)[0x1b00b1];
    if (RVar1 == (unsigned char)0x0) {
      glDisable(0xb71);
    }
    else {
      glEnable(0xb71);
    }
    bVar2 = RVar1 != (unsigned char)0x0;
    glDepthMask(bVar2);
    glEnable(0xbe2);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar3,bVar2);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)puVar3,true);
    glDisable(0xb44);
    cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)puVar3,false);
    for (puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 0x60)); puVar5 != *(undefined8 **)(((unsigned char *)param_1) + 0x68);
        puVar5 = puVar5 + 1) {
      cocos2d_Renderer_processRenderCommand(self,(RenderCommand *)*puVar5);
    }
    cocos2d_Renderer_drawBatchedTriangles(self);
    if (*(MeshCommand **)(((unsigned char *)self) + 0x58) != (MeshCommand *)0x0) {
      cocos2d_MeshCommand_postBatchDraw(*(MeshCommand **)(((unsigned char *)self) + 0x58));
      *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    }
  }
  cocos2d_RenderQueue_restoreRenderState(param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_visitRenderQueue(0x77e25cUL, (void *)static_cast<void (*)(Renderer *, RenderQueue *)>(&cocos2d_Renderer_visitRenderQueue__0x87e25c));
