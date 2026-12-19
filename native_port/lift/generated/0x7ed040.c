#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~DrawNode @ 0x7ed040

/* cocos2d_DrawNode_dtor() */

void __thiscall cocos2d_DrawNode_dtor(DrawNode *self)

{
  undefined *puVar1;
  ulong uVar2;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc48b0) + 0x10;
  free(*(void **)(((unsigned char *)self) + 0x2e0));
  *(undefined8 *)(((unsigned char *)self) + 0x2e0) = 0;
  free(*(void **)(((unsigned char *)self) + 0x2f0));
  *(undefined8 *)(((unsigned char *)self) + 0x2f0) = 0;
  free(*(void **)(((unsigned char *)self) + 0x318));
  *(undefined8 *)(((unsigned char *)self) + 0x318) = 0;
                    /* try { // try from 007ed08c to 007ed11b has its CatchHandler @ 007ed154 */
  glDeleteBuffers(1,((unsigned char *)self) + 0x2c4);
  glDeleteBuffers(1,((unsigned char *)self) + 0x2d4);
  glDeleteBuffers(1,((unsigned char *)self) + 0x2cc);
  *(undefined4 *)(((unsigned char *)self) + 0x2c4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x2cc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x2d4) = 0;
  cocos2d_Configuration_getInstance();
  uVar2 = (decltype(uVar2))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar2 & 1) != 0) {
    cocos2d_GL_bindVAO(0);
    puVar1 = (decltype(puVar1))lift_load(&PTR_glDeleteVertexArraysOESEXT_00bc3d50, 0, 8);
    lift_icall((void *)(PTR_glDeleteVertexArraysOESEXT_00bc3d50), 1,((unsigned char *)self) + 0x2c0);
    lift_icall((void *)(puVar1), 1,((unsigned char *)self) + 0x2d0);
    lift_icall((void *)(puVar1), 1,((unsigned char *)self) + 0x2c8);
    *(undefined4 *)(((unsigned char *)self) + 0x2c8) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x2d0) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x2c0) = 0;
  }
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x3d0));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x380));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x330));
  cocos2d_Node_dtor((Node *)self);
  return;
}

static lift_fn_register lift_reg_cocos2d_DrawNode_dtor_6ed040(0x6ed040UL, (void *)static_cast<void (*)(DrawNode *)>(&cocos2d_DrawNode_dtor));
