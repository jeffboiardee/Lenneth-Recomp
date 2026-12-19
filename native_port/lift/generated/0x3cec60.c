#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addStringTexture @ 0x3cec60

void thunk_0x3cec60(Texture2D *param_1,char *param_2,FontDefinition *param_3)

{
  lift_icall((void *)&PTR_addStringTexture_00bbaec0, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cec60(0x2cec60UL, (void *)static_cast<void (*)(Texture2D *, char *, FontDefinition *)>(&thunk_0x3cec60));
