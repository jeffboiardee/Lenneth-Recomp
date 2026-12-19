#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Play @ 0x3e74d0

/* CSprSSBP_StInfoSSAE_Play(bool) */

undefined8 __thiscall CSprSSBP_StInfoSSAE_Play(StInfoSSAE *self,bool param_1)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
  ((unsigned char *)self)[0xa2] = (unsigned char)param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x0;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_Play(0x2e74d0UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *, bool)>(&CSprSSBP_StInfoSSAE_Play));
