#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CPSApp @ 0x4fea28

/* CPSApp_dtor() */

void __thiscall CPSApp_dtor(CPSApp *self)

{
  return;
}


static lift_fn_register lift_reg_CPSApp_dtor(0x3fea28UL, (void *)static_cast<void (*)(CPSApp *)>(&CPSApp_dtor));
