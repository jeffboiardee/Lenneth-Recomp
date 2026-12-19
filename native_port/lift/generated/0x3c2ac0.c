#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_safecat @ 0x3c2ac0

void thunk_0x3c2ac0__0x3c2ac0(void);
void thunk_0x3c2ac0__0x3c2ac0(void)

{
  lift_icall((void *)&PTR_png_safecat_00bb4df0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2ac0(0x2c2ac0UL, (void *)static_cast<void (*)()>(&thunk_0x3c2ac0__0x3c2ac0));
