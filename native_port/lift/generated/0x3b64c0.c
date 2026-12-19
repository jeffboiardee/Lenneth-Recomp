#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GroupCommandManager @ 0x3b64c0

void __thiscall thunk_0x3b64c0(GroupCommandManager *self)

{
  lift_icall((void *)&PTR_GroupCommandManager_00baeaf0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b64c0(0x2b64c0UL, (void *)static_cast<void (*)(GroupCommandManager *)>(&thunk_0x3b64c0));
