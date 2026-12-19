#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateAlpha @ 0x4ae3f8

/* WindowManager_PARTS_DATA_updateAlpha(int) */

void WindowManager_PARTS_DATA_updateAlpha(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x004ae404. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(ulong)(uint)param_1 + 0x480));
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_updateAlpha(0x3ae3f8UL, (void *)static_cast<void (*)(int)>(&WindowManager_PARTS_DATA_updateAlpha));
