#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetAlpha @ 0x3e7548

/* CSprSSBP_StInfoSSAE_SetAlpha(float) */

void __thiscall CSprSSBP_StInfoSSAE_SetAlpha(StInfoSSAE *self,float param_1)

{
  ((unsigned char *)self)[0x6f] = SUB41((int)(param_1 * 255.0),0);
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetAlpha(0x2e7548UL, (void *)static_cast<void (*)(StInfoSSAE *, float)>(&CSprSSBP_StInfoSSAE_SetAlpha));
