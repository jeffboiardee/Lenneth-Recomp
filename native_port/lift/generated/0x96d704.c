#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_oFFs @ 0x96d704

void lift_c_png_set_oFFs(long param_1,long param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5
                 ) LIFT_C_LABEL("png_set_oFFs");
void lift_c_png_set_oFFs(long param_1,long param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5
                 )

{
  if ((param_1 != 0) && (param_2 != 0)) {
    *(undefined4 *)(param_2 + 0xd4) = param_3;
    *(undefined4 *)(param_2 + 0xd8) = param_4;
    *(undefined1 *)(param_2 + 0xdc) = param_5;
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x100;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_oFFs_86d704(0x86d704UL, (void *)static_cast<void (*)(long, long, undefined4, undefined4, undefined1)>(&lift_c_png_set_oFFs));
