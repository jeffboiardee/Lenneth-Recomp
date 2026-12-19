#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x4caab8

/* FrameWallNode_create() */

Node * FrameWallNode_create(void)

{
  undefined *puVar1;
  Node *self;
  ulong uVar2;
  
  self = (Node *)(lift_new(0x340));
                    /* try { // try from 004caad0 to 004caad3 has its CatchHandler @ 004cab48 */
  cocos2d_Node_Node(self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2790, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x2e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2e0) = 0;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 004caaf0 to 004caafb has its CatchHandler @ 004cab50 */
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
  uVar2 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4e8), self);
  if ((uVar2 & 1) != 0) {
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_FrameWallNode_create(0x3caab8UL, (void *)static_cast<Node * (*)()>(&FrameWallNode_create));
