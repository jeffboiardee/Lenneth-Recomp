#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSizePerVertex @ 0x3bd480

void __thiscall thunk_0x3bd480(VertexBuffer *self)

{
  lift_icall((void *)&PTR_getSizePerVertex_00bb22d0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bd480(0x2bd480UL, (void *)static_cast<void (*)(VertexBuffer *)>(&thunk_0x3bd480));
