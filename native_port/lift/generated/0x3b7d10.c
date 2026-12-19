#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3b7d10 @ 0x3b7d10

void thunk_0x3b7d10(void)

{
  lift_icall((void *)&PTR_ft_mem_free_00baf718);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7d10(0x2b7d10UL, (void *)static_cast<void (*)()>(&thunk_0x3b7d10));
