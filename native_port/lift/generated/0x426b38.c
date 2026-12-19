#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuBase @ 0x426b38

/* CMenuBase_dtor() */

void __thiscall CMenuBase_dtor(CMenuBase *self)

{
  return;
}


static lift_fn_register lift_reg_CMenuBase_dtor(0x326b38UL, (void *)static_cast<void (*)(CMenuBase *)>(&CMenuBase_dtor));
