#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSizePerIndex @ 0x3b9900

void __thiscall thunk_0x3b9900(IndexBuffer *self)

{
  lift_icall((void *)&PTR_getSizePerIndex_00bb0510, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9900(0x2b9900UL, (void *)static_cast<void (*)(IndexBuffer *)>(&thunk_0x3b9900));
