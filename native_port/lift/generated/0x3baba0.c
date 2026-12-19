#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Data @ 0x3baba0

void __thiscall thunk_0x3baba0(Data *self)

{
  lift_icall((void *)&PTR_Data_00bb0e60, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3baba0(0x2baba0UL, (void *)static_cast<void (*)(Data *)>(&thunk_0x3baba0));
