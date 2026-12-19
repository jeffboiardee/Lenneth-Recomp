#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetSwipe @ 0x3e7684

/* CSprSSBP_StInfoSSAE_SetSwipe(bool) */

undefined8 __thiscall CSprSSBP_StInfoSSAE_SetSwipe(StInfoSSAE *self,bool param_1)

{
  ((unsigned char *)self)[0x2b] = (unsigned char)param_1;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetSwipe(0x2e7684UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *, bool)>(&CSprSSBP_StInfoSSAE_SetSwipe));
