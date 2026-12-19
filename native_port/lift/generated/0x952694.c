#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_IHDR @ 0x952694

void lift_c_png_check_IHDR(long param_1,uint param_2,uint param_3,int param_4,uint param_5,int param_6,
                   int param_7,int param_8) LIFT_C_LABEL("png_check_IHDR");
void lift_c_png_check_IHDR(long param_1,uint param_2,uint param_3,int param_4,uint param_5,int param_6,
                   int param_7,int param_8)

{
  uint uVar1;
  bool bVar2;
  
  if (param_2 == 0) {
    bVar2 = true;
    png_warning(param_1,"Image width is zero in IHDR");
  }
  else if ((int)param_2 < 0) {
    bVar2 = true;
    png_warning(param_1,"Invalid image width in IHDR");
  }
  else {
    bVar2 = false;
    if (*(uint *)(param_1 + 0x494) < param_2) {
      bVar2 = true;
      png_warning(param_1,"Image width exceeds user limit in IHDR");
    }
  }
  if (param_3 == 0) {
    bVar2 = true;
    png_warning(param_1,"Image height is zero in IHDR");
  }
  else if ((int)param_3 < 0) {
    bVar2 = true;
    png_warning(param_1,"Invalid image height in IHDR");
  }
  else if (*(uint *)(param_1 + 0x498) < param_3) {
    bVar2 = true;
    png_warning(param_1,"Image height exceeds user limit in IHDR");
  }
  if (((1 < param_4 - 1U) && ((param_4 - 4U & 0xfffffffb) != 0)) && (param_4 != 0x10)) {
    bVar2 = true;
    png_warning(param_1,"Invalid bit depth in IHDR");
  }
  uVar1 = param_5 & 0xfffffffb;
  if ((uVar1 == 1) || (6 < param_5)) {
    bVar2 = true;
    png_warning(param_1,"Invalid color type in IHDR");
  }
  if (((8 < param_4) && (param_5 == 3)) || (((uVar1 == 2 || (param_5 == 4)) && (param_4 < 8)))) {
    bVar2 = true;
    png_warning(param_1,"Invalid color type/bit depth combination in IHDR");
  }
  if (1 < param_6) {
    bVar2 = true;
    png_warning(param_1,"Unknown interlace method in IHDR");
  }
  if (param_7 != 0) {
    bVar2 = true;
    png_warning(param_1,"Unknown compression method in IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) >> 0xc & 1) == 0) {
LAB_009527e4:
    if ((param_8 != 0) &&
       ((((param_8 != 0x40 || ((*(uint *)(param_1 + 0x450) >> 2 & 1) == 0)) ||
         ((*(uint *)(param_1 + 0x164) >> 0xc & 1) != 0)) || (uVar1 != 2)))) {
LAB_009527f8:
      png_warning(param_1,"Unknown filter method in IHDR");
      if ((*(uint *)(param_1 + 0x164) >> 0xc & 1) != 0) {
        png_warning(param_1,"Invalid filter method in IHDR");
      }
      goto LAB_00952820;
    }
  }
  else {
    if (*(int *)(param_1 + 0x450) != 0) {
      png_warning(param_1,"MNG features are not allowed in a PNG datastream");
      goto LAB_009527e4;
    }
    if (param_8 != 0) goto LAB_009527f8;
  }
  if (!bVar2) {
    return;
  }
LAB_00952820:
                    /* WARNING: Subroutine does not return */
  png_error(param_1,"Invalid IHDR data");
}

static lift_fn_register lift_reg_lift_c_png_check_IHDR_852694(0x852694UL, (void *)static_cast<void (*)(long, uint, uint, int, uint, int, int, int)>(&lift_c_png_check_IHDR));
