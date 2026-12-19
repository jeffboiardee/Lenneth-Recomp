#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_safecat @ 0x9580d4

ulong lift_c_png_safecat(long param_1,ulong param_2,ulong param_3,char *param_4) LIFT_C_LABEL("png_safecat");
ulong lift_c_png_safecat(long param_1,ulong param_2,ulong param_3,char *param_4)

{
  ulong uVar1;
  char cVar2;
  
  uVar1 = param_3;
  if ((param_1 != 0) && (param_3 < param_2)) {
    if ((param_4 != (char *)0x0) && ((cVar2 = *param_4, cVar2 != '\0' && (param_3 < param_2 - 1))))
    {
      do {
        uVar1 = uVar1 + 1;
        *(char *)(param_1 + uVar1 + -1) = cVar2;
        cVar2 = param_4[uVar1 - param_3];
        if (cVar2 == '\0') break;
      } while (uVar1 < param_2 - 1);
    }
    *(undefined1 *)(param_1 + uVar1) = 0;
  }
  return uVar1;
}

static lift_fn_register lift_reg_lift_c_png_safecat_8580d4(0x8580d4UL, (void *)static_cast<ulong (*)(long, ulong, ulong, char *)>(&lift_c_png_safecat));
