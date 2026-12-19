#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuTitle @ 0x43f6d0

/* CMenuTitle_dtor() */

void __thiscall CMenuTitle_dtor__0x43f6d0(CMenuTitle *self)

{
  CMenuTitle_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_CMenuTitle_dtor(0x33f6d0UL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_dtor__0x43f6d0));
