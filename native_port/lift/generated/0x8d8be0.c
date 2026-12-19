#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVBO @ 0x8d8be0

/* cocos2d_VertexBuffer_getVBO() const */

undefined4 __thiscall cocos2d_VertexBuffer_getVBO(VertexBuffer *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x18);
}


static lift_fn_register lift_reg_cocos2d_VertexBuffer_getVBO(0x7d8be0UL, (void *)static_cast<undefined4 (*)(VertexBuffer *)>(&cocos2d_VertexBuffer_getVBO));
