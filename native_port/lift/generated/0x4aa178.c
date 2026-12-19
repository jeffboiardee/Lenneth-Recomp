#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// frameBufferOffsetY @ 0x4aa178

/* GWindowManager_frameBufferOffsetY() */

long GWindowManager_frameBufferOffsetY(void)

{
  return (ulong)(*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) == 2) << 4;
}


static lift_fn_register lift_reg_GWindowManager_frameBufferOffsetY(0x3aa178UL, (void *)static_cast<long (*)()>(&GWindowManager_frameBufferOffsetY));
