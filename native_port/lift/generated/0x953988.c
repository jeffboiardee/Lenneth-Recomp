#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_rgb_coefficients @ 0x953988

void lift_c_png_colorspace_set_rgb_coefficients(long param_1) LIFT_C_LABEL("png_colorspace_set_rgb_coefficients");
void lift_c_png_colorspace_set_rgb_coefficients(long param_1)

{
  int iVar1;
  int iVar2;
  uint local_c;
  uint local_8;
  uint local_4;
  
  if (*(char *)(param_1 + 0x449) != '\0') {
    return;
  }
  if ((*(ushort *)(param_1 + 0x55a) >> 1 & 1) == 0) {
    return;
  }
  local_c = *(uint *)(param_1 + 0x538);
  local_8 = *(uint *)(param_1 + 0x544);
  local_4 = *(uint *)(param_1 + 0x550);
  iVar2 = local_4 + local_c + local_8;
  if ((((((iVar2 < 1) || ((int)local_c < 0)) ||
        (iVar1 = png_muldiv(&local_c,local_c,0x8000,iVar2), iVar1 == 0)) ||
       ((0x8000 < local_c || ((int)local_8 < 0)))) ||
      ((iVar1 = png_muldiv(&local_8,local_8,0x8000,iVar2), iVar1 == 0 ||
       ((0x8000 < local_8 || ((int)local_4 < 0)))))) ||
     ((iVar2 = png_muldiv(&local_4,local_4,0x8000,iVar2), iVar2 == 0 || (0x8000 < local_4)))) {
LAB_00953ae8:
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal error handling cHRM->XYZ");
  }
  iVar2 = local_c + local_8;
  iVar1 = local_4 + iVar2;
  if (0x8001 < iVar1) goto LAB_00953ae8;
  if (iVar1 == 0x8001) {
    iVar1 = -1;
    if ((int)local_8 < (int)local_c) goto LAB_00953a78;
LAB_00953ab4:
    if ((int)local_8 < (int)local_4) {
      if ((int)local_8 <= (int)local_c) goto LAB_00953a78;
      goto LAB_00953a80;
    }
    local_8 = local_8 + iVar1;
    iVar2 = local_c + local_8;
  }
  else {
    if (iVar1 == 0x8000) goto LAB_00953a94;
    iVar1 = 1;
    if ((int)local_c <= (int)local_8) goto LAB_00953ab4;
LAB_00953a78:
    if ((int)local_c < (int)local_4) {
LAB_00953a80:
      local_4 = local_4 + iVar1;
    }
    else {
      local_c = local_c + iVar1;
      iVar2 = local_8 + local_c;
    }
  }
  if (iVar2 + local_4 != 0x8000) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal error handling cHRM coefficients");
  }
LAB_00953a94:
  *(short *)(param_1 + 0x44a) = (short)local_c;
  *(short *)(param_1 + 0x44c) = (short)local_8;
  return;
}

static lift_fn_register lift_reg_lift_c_png_colorspace_set_rgb_coefficients_853988(0x853988UL, (void *)static_cast<void (*)(long)>(&lift_c_png_colorspace_set_rgb_coefficients));
