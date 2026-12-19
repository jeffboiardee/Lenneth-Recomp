#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_inverse_dct @ 0x3d4720

void thunk_0x3d4720__0x3d4720(void);
void thunk_0x3d4720__0x3d4720(void)

{
  lift_icall((void *)&PTR_jinit_inverse_dct_00bbdc20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4720(0x2d4720UL, (void *)static_cast<void (*)()>(&thunk_0x3d4720__0x3d4720));
