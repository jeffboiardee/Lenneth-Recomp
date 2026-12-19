#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ResourceSet @ 0x40daa8

/* ss_ResourceSet_dtor() */

void __thiscall ss_ResourceSet_dtor__0x40daa8(ResourceSet *self)

{
  ss_ResourceSet_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_ResourceSet_dtor__0x40daa8(0x30daa8UL, (void *)static_cast<void (*)(ResourceSet *)>(&ss_ResourceSet_dtor__0x40daa8));
