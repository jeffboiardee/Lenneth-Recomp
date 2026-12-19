#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBackGroundAlpha @ 0x422b3c

/* CVPDataBase_setBackGroundAlpha(float) */

void CVPDataBase_setBackGroundAlpha(float param_1)

{
  if ((FSprite *)lift_load(&DAT_00c23d68, 0, 8) == (FSprite *)0x0) {
    return;
  }
  FSprite_setOpacity(lift_load_arg(&DAT_00c23d68),(uchar)(int)(param_1 * 255.0));
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setBackGroundAlpha(0x322b3cUL, (void *)static_cast<void (*)(float)>(&CVPDataBase_setBackGroundAlpha));
