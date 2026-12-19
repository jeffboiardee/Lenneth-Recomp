#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCenter @ 0x4b3ba4

/* ScrollModule_setCenter(float, float, int, float, float, cocos2d::Node*) */

void __thiscall
ScrollModule_setCenter(ScrollModule *self,float param_1,float param_2,int param_3,float param_4,float param_5,
          Node *param_6)

{
  Node *pNVar1;
  undefined *puVar2;
  long *plVar3;
  ScissorNode *this_00;
  float fVar4;
  
  *(float *)(((unsigned char *)self) + 0xc4) = param_4;
  *(float *)(((unsigned char *)self) + 200) = param_5;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xff) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc03a0, 0, 8);
  *(float *)(((unsigned char *)self) + 0xbc) = param_1;
  *(float *)(((unsigned char *)self) + 0xc0) = 719.0 - param_2;
  fVar4 = *(float *)(puVar2 + 0xc);
  *(undefined4 *)(((unsigned char *)self) + 0xd4) = 0;
  *(float *)(((unsigned char *)self) + 0xd8) = (fVar4 + -720.0) * 0.5;
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x98));
  pNVar1 = (Node *)(*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
  if (param_6 != (Node *)0x0) {
    pNVar1 = (Node *)(param_6);
  }
  *(Node **)(((unsigned char *)self) + 0x90) = pNVar1;
  if (plVar3 == (long *)0x0) {
    this_00 = (ScissorNode *)(lift_new(0x380));
                    /* try { // try from 004b3c48 to 004b3c4b has its CatchHandler @ 004b3ccc */
    ScissorNode_ScissorNode(this_00);
    *(ScissorNode **)(((unsigned char *)self) + 0x98) = this_00;
    lift_icall((void *)(*(long *)((unsigned char *)pNVar1) + 0x200), pNVar1,this_00,param_3);
  }
  else {
    lift_icall((void *)(*plVar3 + 0x18), plVar3,param_3);
  }
  ScissorNode_setScissorPosition(*(ScissorNode **)(((unsigned char *)self) + 0x98),*(float *)(((unsigned char *)self) + 0xbc) - *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * 0.5);
  ScissorNode_setScissorSize(*(ScissorNode **)(((unsigned char *)self) + 0x98),*(float *)(((unsigned char *)self) + 0xc4),*(float *)(((unsigned char *)self) + 200));
  ScissorNode_setTargetOffsetNode(*(ScissorNode **)(((unsigned char *)self) + 0x98),pNVar1);
  *(undefined2 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe4) = 0xc61c3c00;
  *(undefined4 *)(((unsigned char *)self) + 0xb8) = 0;
  return;
}


static lift_fn_register lift_reg_ScrollModule_setCenter(0x3b3ba4UL, (void *)static_cast<void (*)(ScrollModule *, float, float, int, float, float, Node *)>(&ScrollModule_setCenter));
