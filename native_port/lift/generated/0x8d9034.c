#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSizePerIndex @ 0x8d9034

/* cocos2d_IndexBuffer_getSizePerIndex() const */

undefined4 __thiscall cocos2d_IndexBuffer_getSizePerIndex(IndexBuffer *self)

{
  undefined4 uVar1;
  
  uVar1 = 2;
  if (*(int *)(((unsigned char *)self) + 0x10) != 0) {
    uVar1 = 4;
  }
  return uVar1;
}


static lift_fn_register lift_reg_cocos2d_IndexBuffer_getSizePerIndex(0x7d9034UL, (void *)static_cast<undefined4 (*)(IndexBuffer *)>(&cocos2d_IndexBuffer_getSizePerIndex));
