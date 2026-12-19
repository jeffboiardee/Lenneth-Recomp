#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_correct @ 0x3bf160

void thunk_0x3bf160__0x3bf160(void);
void thunk_0x3bf160__0x3bf160(void)

{
  lift_icall((void *)&PTR_png_gamma_correct_00bb3140);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bf160(0x2bf160UL, (void *)static_cast<void (*)()>(&thunk_0x3bf160__0x3bf160));
