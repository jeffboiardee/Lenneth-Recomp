#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x4b6790

/* ScissorNode_create() */

Node * ScissorNode_create(void)

{
  Node *self;
  ulong uVar1;
  
  self = (Node *)(lift_new(0x380));
                    /* try { // try from 004b67a8 to 004b67ab has its CatchHandler @ 004b682c */
  cocos2d_Node_Node(self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc30b0) + 0x10;
                    /* try { // try from 004b67c0 to 004b67c7 has its CatchHandler @ 004b681c */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x2c0));
                    /* try { // try from 004b67cc to 004b67cf has its CatchHandler @ 004b6808 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x310));
  *(undefined8 *)(((unsigned char *)self) + 0x370) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x368) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x360) = 0;
  uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4e8), self);
  if ((uVar1 & 1) != 0) {
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_ScissorNode_create(0x3b6790UL, (void *)static_cast<Node * (*)()>(&ScissorNode_create));
