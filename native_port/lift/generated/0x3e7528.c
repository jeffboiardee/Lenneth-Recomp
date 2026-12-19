#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Pause @ 0x3e7528

/* CSprSSBP_StInfoSSAE_Pause() */

undefined8 __thiscall CSprSSBP_StInfoSSAE_Pause(StInfoSSAE *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_Pause(0x2e7528UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_Pause));
