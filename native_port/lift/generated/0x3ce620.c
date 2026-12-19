#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindPredefinedVertexAttribs @ 0x3ce620

void __thiscall thunk_0x3ce620(GLProgram *self)

{
  lift_icall((void *)&PTR_bindPredefinedVertexAttribs_00bbaba0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce620(0x2ce620UL, (void *)static_cast<void (*)(GLProgram *)>(&thunk_0x3ce620));
