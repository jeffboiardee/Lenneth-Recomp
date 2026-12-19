#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Player @ 0x405904

/* ss_Player_dtor() */

void __thiscall ss_Player_dtor__0x405904(Player *self)

{
  ss_Player_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_Player_dtor__0x405904(0x305904UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_dtor__0x405904));
