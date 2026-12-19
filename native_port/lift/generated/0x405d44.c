#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLoop @ 0x405d44

/* ss_Player_setLoop(int) */

void __thiscall ss_Player_setLoop(Player *self,int param_1)

{
  if (-1 < param_1) {
    *(int *)(((unsigned char *)self) + 0x54c) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setLoop(0x305d44UL, (void *)static_cast<void (*)(Player *, int)>(&ss_Player_setLoop));
