#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIgnoreContentScaleFactor @ 0x3b9dd0

void __thiscall thunk_0x3b9dd0(AtlasNode *self,bool param_1)

{
  lift_icall((void *)&PTR_setIgnoreContentScaleFactor_00bb0778, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9dd0(0x2b9dd0UL, (void *)static_cast<void (*)(AtlasNode *, bool)>(&thunk_0x3b9dd0));
