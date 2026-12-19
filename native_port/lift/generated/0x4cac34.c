#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setMapName @ 0x4cac34

/* FrameWallNode_setMapName(int) */

void __thiscall FrameWallNode_setMapName(FrameWallNode *self,int param_1)

{
  return;
}

static lift_fn_register lift_reg_FrameWallNode_setMapName_3cac34(0x3cac34UL, (void *)static_cast<void (*)(FrameWallNode *, int)>(&FrameWallNode_setMapName));
