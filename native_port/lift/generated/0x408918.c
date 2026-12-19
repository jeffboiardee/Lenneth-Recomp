#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stop @ 0x408918

/* ss_Player_stop() */

void __thiscall ss_Player_stop(Player *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x554) = 0x0;
  return;
}


static lift_fn_register lift_reg_ss_Player_stop(0x308918UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_stop));
