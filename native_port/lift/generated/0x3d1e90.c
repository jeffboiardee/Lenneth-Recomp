#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d1e90 @ 0x3d1e90

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void thunk_0x3d1e90(void *__ptr)

{
  lift_icall((void *)&PTR_FT_Done_Memory_00bbc7d8, __ptr);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1e90(0x2d1e90UL, (void *)static_cast<void (*)(void *)>(&thunk_0x3d1e90));
