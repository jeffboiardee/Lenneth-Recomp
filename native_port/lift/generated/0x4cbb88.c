#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsSideFunc @ 0x4cbb88

/* FrameWallNode_getIsSideFunc() */

unsigned long __thiscall FrameWallNode_getIsSideFunc(FrameWallNode *self)

{
  return ((unsigned char *)self)[800];
}


static lift_fn_register lift_reg_FrameWallNode_getIsSideFunc(0x3cbb88UL, (void *)static_cast<unsigned long (*)(FrameWallNode *)>(&FrameWallNode_getIsSideFunc));
