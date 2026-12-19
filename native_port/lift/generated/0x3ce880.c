#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_chromaticities @ 0x3ce880

void thunk_0x3ce880__0x3ce880(void);
void thunk_0x3ce880__0x3ce880(void)

{
  lift_icall((void *)&PTR_png_colorspace_set_chromaticities_00bbacd0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce880(0x2ce880UL, (void *)static_cast<void (*)()>(&thunk_0x3ce880__0x3ce880));
