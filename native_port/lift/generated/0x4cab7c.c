#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FrameWallNode @ 0x4cab7c

/* FrameWallNode_FrameWallNode() */

void __thiscall FrameWallNode_FrameWallNode(FrameWallNode *self)

{
  undefined *puVar1;
  
  cocos2d_Node_Node((Node *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2790, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x2e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2e0) = 0;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 004cabac to 004cabb7 has its CatchHandler @ 004cabe4 */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x2f0));
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x2f8));
  *(undefined8 *)(((unsigned char *)self) + 0x308) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x300) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x318) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x310) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x31d) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x328) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x338) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x330) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2d8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2d0) = 0;
  return;
}


static lift_fn_register lift_reg_FrameWallNode_FrameWallNode(0x3cab7cUL, (void *)static_cast<void (*)(FrameWallNode *)>(&FrameWallNode_FrameWallNode));
