#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuOption @ 0x42cc6c

/* CMenuOption_dtor() */

void __thiscall CMenuOption_dtor__0x42cc6c(CMenuOption *self)

{
  CMenuOption_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_CMenuOption_dtor(0x32cc6cUL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_dtor__0x42cc6c));
