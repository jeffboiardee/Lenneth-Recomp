#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isNull @ 0x3c7860

void __thiscall thunk_0x3c7860(Data *self)

{
  lift_icall((void *)&PTR_isNull_00bb74c0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7860(0x2c7860UL, (void *)static_cast<void (*)(Data *)>(&thunk_0x3c7860));
