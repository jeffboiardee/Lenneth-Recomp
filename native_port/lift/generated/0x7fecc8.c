#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotation3D @ 0x7fecc8

/* cocos2d_Node_getRotation3D() const */

void __thiscall cocos2d_Node_getRotation3D(Node *self)

{
  Vec3 *in_x8;
  
  cocos2d_Vec3_Vec3(in_x8,*(float *)(((unsigned char *)self) + 0xc),*(float *)(((unsigned char *)self) + 0x10),*(float *)(((unsigned char *)self) + 0x14));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getRotation3D(0x6fecc8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getRotation3D));
