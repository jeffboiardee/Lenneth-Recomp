#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CustomSprite @ 0x40a6d0

/* ss_CustomSprite_dtor() */

void __thiscall ss_CustomSprite_dtor__0x40a6d0(CustomSprite *self)

{
  ss_CustomSprite_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_dtor__0x40a6d0(0x30a6d0UL, (void *)static_cast<void (*)(CustomSprite *)>(&ss_CustomSprite_dtor__0x40a6d0));
