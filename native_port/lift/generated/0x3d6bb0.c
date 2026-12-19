#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// adler32 @ 0x3d6bb0

void thunk_0x3d6bb0__0x3d6bb0(void);
void thunk_0x3d6bb0__0x3d6bb0(void)

{
  lift_icall((void *)&PTR_adler32_00bbee68);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6bb0(0x2d6bb0UL, (void *)static_cast<void (*)()>(&thunk_0x3d6bb0__0x3d6bb0));
