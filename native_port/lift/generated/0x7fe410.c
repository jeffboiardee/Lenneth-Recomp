#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x7fe410

/* cocos2d_Node_create() */

Node * cocos2d_Node_create(void)

{
  Node *self;
  ulong uVar1;
  
  self = (Node *)(lift_new(0x2c0));
  if (self != (Node *)0x0) {
                    /* try { // try from 007fe434 to 007fe43b has its CatchHandler @ 007fe480 */
    cocos2d_Node_Node(self);
    uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4e8), self);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Node *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_Node_create(0x6fe410UL, (void *)static_cast<Node * (*)()>(&cocos2d_Node_create));
