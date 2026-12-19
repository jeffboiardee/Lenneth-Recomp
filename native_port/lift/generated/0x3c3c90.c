#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_text_2 @ 0x3c3c90

void thunk_0x3c3c90__0x3c3c90(void);
void thunk_0x3c3c90__0x3c3c90(void)

{
  lift_icall((void *)&PTR_png_set_text_2_00bb56d8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3c90(0x2c3c90UL, (void *)static_cast<void (*)()>(&thunk_0x3c3c90__0x3c3c90));
