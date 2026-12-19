#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AtlasNode @ 0x3d5670

void __thiscall thunk_0x3d5670(AtlasNode *self)

{
  lift_icall((void *)&PTR_AtlasNode_00bbe3c8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5670(0x2d5670UL, (void *)static_cast<void (*)(AtlasNode *)>(&thunk_0x3d5670));
