#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaterialID @ 0x8d64f4

/* cocos2d_MeshCommand_getMaterialID() const */

undefined4 __thiscall cocos2d_MeshCommand_getMaterialID(MeshCommand *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x34);
}


static lift_fn_register lift_reg_cocos2d_MeshCommand_getMaterialID(0x7d64f4UL, (void *)static_cast<undefined4 (*)(MeshCommand *)>(&cocos2d_MeshCommand_getMaterialID));
