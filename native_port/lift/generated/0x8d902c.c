#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getType @ 0x8d902c

/* cocos2d_IndexBuffer_getType() const */

undefined4 __thiscall cocos2d_IndexBuffer_getType(IndexBuffer *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x10);
}


static lift_fn_register lift_reg_cocos2d_IndexBuffer_getType(0x7d902cUL, (void *)static_cast<undefined4 (*)(IndexBuffer *)>(&cocos2d_IndexBuffer_getType));
