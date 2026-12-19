#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFirstOnceUpdateFlag @ 0x4cac20

/* FrameWallNode_getFirstOnceUpdateFlag() */

unsigned long __thiscall FrameWallNode_getFirstOnceUpdateFlag(FrameWallNode *self)

{
  return ((unsigned char *)self)[0x324];
}


static lift_fn_register lift_reg_FrameWallNode_getFirstOnceUpdateFlag(0x3cac20UL, (void *)static_cast<unsigned long (*)(FrameWallNode *)>(&FrameWallNode_getFirstOnceUpdateFlag));
