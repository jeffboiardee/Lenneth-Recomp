#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~bootpspScene @ 0x419078

/* thunk_0x419078() */

void __thiscall thunk_0x419078(bootpspScene *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x419078(0x319078UL, (void *)static_cast<void (*)(bootpspScene *)>(&thunk_0x419078));
