#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setStep @ 0x405d34

/* ss_Player_setStep(float) */

void __thiscall ss_Player_setStep(Player *self,float param_1)

{
  *(float *)(((unsigned char *)self) + 0x548) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setStep(0x305d34UL, (void *)static_cast<void (*)(Player *, float)>(&ss_Player_setStep));
