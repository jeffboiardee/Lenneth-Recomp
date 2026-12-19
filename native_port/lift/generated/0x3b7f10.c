#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_memory_mgr @ 0x3b7f10

void thunk_0x3b7f10__0x3b7f10(void);
void thunk_0x3b7f10__0x3b7f10(void)

{
  lift_icall((void *)&PTR_jinit_memory_mgr_00baf818);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7f10(0x2b7f10UL, (void *)static_cast<void (*)()>(&thunk_0x3b7f10__0x3b7f10));
