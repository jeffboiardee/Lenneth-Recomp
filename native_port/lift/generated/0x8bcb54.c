#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIgnoreContentScaleFactor @ 0x8bcb54

/* cocos2d_AtlasNode_setIgnoreContentScaleFactor(bool) */

void __thiscall cocos2d_AtlasNode_setIgnoreContentScaleFactor(AtlasNode *self,bool param_1)

{
  ((unsigned char *)self)[0x304] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_AtlasNode_setIgnoreContentScaleFactor(0x7bcb54UL, (void *)static_cast<void (*)(AtlasNode *, bool)>(&cocos2d_AtlasNode_setIgnoreContentScaleFactor));
