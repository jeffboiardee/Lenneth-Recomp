#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transform @ 0x8010c4

/* cocos2d_Node_transform(cocos2d::Mat4 const&) */

void __thiscall cocos2d_Node_transform(Node *self,Mat4 *param_1)

{
  Mat4 *pMVar1;
  Mat4 *in_x8;
  
  pMVar1 = (Mat4 *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3d8), self);
  cocos2d_Mat4_Mat4(in_x8,param_1);
                    /* try { // try from 008010f8 to 00801103 has its CatchHandler @ 00801114 */
  cocos2d_Mat4_multiply(in_x8,pMVar1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_transform(0x7010c4UL, (void *)static_cast<void (*)(Node *, Mat4 *)>(&cocos2d_Node_transform));
