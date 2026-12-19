#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// tgaFlipImage @ 0x3bdea0

void thunk_0x3bdea0(sImageTGA *param_1)

{
  lift_icall((void *)&PTR_tgaFlipImage_00bb27e0, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bdea0(0x2bdea0UL, (void *)static_cast<void (*)(sImageTGA *)>(&thunk_0x3bdea0));
