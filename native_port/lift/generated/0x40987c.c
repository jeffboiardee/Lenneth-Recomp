#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setContentScaleEneble @ 0x40987c

/* ss_Player_setContentScaleEneble(bool) */

void __thiscall ss_Player_setContentScaleEneble(Player *self,bool param_1)

{
  ((unsigned char *)self)[0x558] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setContentScaleEneble(0x30987cUL, (void *)static_cast<void (*)(Player *, bool)>(&ss_Player_setContentScaleEneble));
