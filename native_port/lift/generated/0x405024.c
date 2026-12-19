#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SS5Manager @ 0x405024

/* ss_SS5Manager_dtor() */

void __thiscall ss_SS5Manager_dtor__0x405024(SS5Manager *self)

{
  ss_SS5Manager_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_dtor__0x405024(0x305024UL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_dtor__0x405024));
