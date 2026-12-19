#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuBase @ 0x426b3c

/* thunk_0x426b3c() */

void __thiscall thunk_0x426b3c(CMenuBase *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x426b3c(0x326b3cUL, (void *)static_cast<void (*)(CMenuBase *)>(&thunk_0x426b3c));
