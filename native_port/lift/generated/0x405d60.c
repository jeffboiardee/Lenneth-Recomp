#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFrameSkipEnabled @ 0x405d60

/* ss_Player_setFrameSkipEnabled(bool) */

void __thiscall ss_Player_setFrameSkipEnabled(Player *self,bool param_1)

{
  ((unsigned char *)self)[0x540] = (unsigned char)param_1;
  *(float *)(((unsigned char *)self) + 0x544) = (float)(int)*(float *)(((unsigned char *)self) + 0x544);
  return;
}


static lift_fn_register lift_reg_ss_Player_setFrameSkipEnabled(0x305d60UL, (void *)static_cast<void (*)(Player *, bool)>(&ss_Player_setFrameSkipEnabled));
