#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3ba010 @ 0x3ba010

void thunk_0x3ba010(void)

{
  lift_icall((void *)&PTR_FT_Stream_Free_00bb0898);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba010(0x2ba010UL, (void *)static_cast<void (*)()>(&thunk_0x3ba010));
