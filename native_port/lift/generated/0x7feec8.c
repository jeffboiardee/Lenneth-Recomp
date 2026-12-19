#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotationQuat @ 0x7feec8

/* cocos2d_Node_getRotationQuat() const */

void __thiscall cocos2d_Node_getRotationQuat(Node *self)

{
  Quaternion *in_x8;
  
  cocos2d_Quaternion_Quaternion(in_x8,(Quaternion *)(((unsigned char *)self) + 0x1c));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getRotationQuat(0x6feec8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getRotationQuat));
