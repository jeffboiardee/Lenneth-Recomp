#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_1pass_quantizer @ 0x3d6510

void thunk_0x3d6510__0x3d6510(void);
void thunk_0x3d6510__0x3d6510(void)

{
  lift_icall((void *)&PTR_jinit_1pass_quantizer_00bbeb18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6510(0x2d6510UL, (void *)static_cast<void (*)()>(&thunk_0x3d6510__0x3d6510));
