#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuMakerLogo @ 0x42fb44

/* CMenuMakerLogo_dtor() */

void __thiscall CMenuMakerLogo_dtor(CMenuMakerLogo *self)

{
  CMenuBase_dtor((CMenuBase *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_dtor(0x32fb44UL, (void *)static_cast<void (*)(CMenuMakerLogo *)>(&CMenuMakerLogo_dtor));
