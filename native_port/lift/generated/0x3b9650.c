#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_expand_gray_1_2_4_to_8 @ 0x3b9650

void thunk_0x3b9650__0x3b9650(void);
void thunk_0x3b9650__0x3b9650(void)

{
  lift_icall((void *)&PTR_png_set_expand_gray_1_2_4_to_8_00bb03b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9650(0x2b9650UL, (void *)static_cast<void (*)()>(&thunk_0x3b9650__0x3b9650));
