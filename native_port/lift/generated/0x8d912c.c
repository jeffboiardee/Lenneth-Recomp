#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVBO @ 0x8d912c

/* cocos2d_IndexBuffer_getVBO() const */

undefined4 __thiscall cocos2d_IndexBuffer_getVBO(IndexBuffer *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0xc);
}


static lift_fn_register lift_reg_cocos2d_IndexBuffer_getVBO(0x7d912cUL, (void *)static_cast<undefined4 (*)(IndexBuffer *)>(&cocos2d_IndexBuffer_getVBO));
