#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Stop @ 0x3e7510

/* CSprSSBP_StInfoSSAE_Stop() */

undefined8 __thiscall CSprSSBP_StInfoSSAE_Stop(StInfoSSAE *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x0;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_Stop(0x2e7510UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_Stop));
