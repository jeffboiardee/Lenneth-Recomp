#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// fillVerticesAndIndices @ 0x3cf700

void __thiscall thunk_0x3cf700(Renderer *self,TrianglesCommand *param_1)

{
  lift_icall((void *)&PTR_fillVerticesAndIndices_00bbb410, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf700(0x2cf700UL, (void *)static_cast<void (*)(Renderer *, TrianglesCommand *)>(&thunk_0x3cf700));
