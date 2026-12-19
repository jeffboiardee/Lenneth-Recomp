#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFirstOnceUpdateFlag @ 0x4cac28

/* FrameWallNode_setFirstOnceUpdateFlag(bool) */

void __thiscall FrameWallNode_setFirstOnceUpdateFlag(FrameWallNode *self,bool param_1)

{
  ((unsigned char *)self)[0x324] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_FrameWallNode_setFirstOnceUpdateFlag(0x3cac28UL, (void *)static_cast<void (*)(FrameWallNode *, bool)>(&FrameWallNode_setFirstOnceUpdateFlag));
