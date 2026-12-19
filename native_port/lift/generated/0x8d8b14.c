#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSizePerVertex @ 0x8d8b14

/* cocos2d_VertexBuffer_getSizePerVertex() const */

undefined4 __thiscall cocos2d_VertexBuffer_getSizePerVertex(VertexBuffer *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x1c);
}


static lift_fn_register lift_reg_cocos2d_VertexBuffer_getSizePerVertex(0x7d8b14UL, (void *)static_cast<undefined4 (*)(VertexBuffer *)>(&cocos2d_VertexBuffer_getSizePerVertex));
