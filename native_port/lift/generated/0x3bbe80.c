#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsATITC @ 0x3bbe80

void __thiscall thunk_0x3bbe80(Configuration *self)

{
  lift_icall((void *)&PTR_supportsATITC_00bb17d0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bbe80(0x2bbe80UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3bbe80));
