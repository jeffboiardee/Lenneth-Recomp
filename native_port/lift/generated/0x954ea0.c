#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_gamma @ 0x954ea0

void lift_c_png_colorspace_set_gamma(long param_1,int *param_2,int param_3) LIFT_C_LABEL("png_colorspace_set_gamma");
void lift_c_png_colorspace_set_gamma(long param_1,int *param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  char *pcVar3;
  undefined4 local_4;
  
  if (0x2540be30 < param_3 - 0x10U) {
    uVar1 = *(ushort *)((long)param_2 + 0x4a);
    pcVar3 = (char *)("gamma value out of range");
LAB_00954f20:
    *(ushort *)((long)param_2 + 0x4a) = uVar1 | 0x8000;
    png_chunk_report(param_1,pcVar3,1);
    return;
  }
  if ((*(uint *)(param_1 + 0x164) >> 0xf & 1) == 0) {
    uVar1 = *(ushort *)((long)param_2 + 0x4a);
  }
  else {
    uVar1 = *(ushort *)((long)param_2 + 0x4a);
    if ((uVar1 >> 3 & 1) != 0) {
      pcVar3 = (char *)("duplicate");
      goto LAB_00954f20;
    }
  }
  if (-1 < (short)uVar1) {
    if ((uVar1 & 1) != 0) {
      iVar2 = png_muldiv(&local_4,*param_2,100000,param_3);
      if ((iVar2 == 0) || (iVar2 = png_gamma_significant(local_4), iVar2 != 0)) {
        if ((*(ushort *)((long)param_2 + 0x4a) >> 5 & 1) != 0) {
          png_chunk_report(param_1,"gamma value does not match sRGB",2);
          return;
        }
        png_chunk_report(param_1,"gamma value does not match libpng estimate",0);
        uVar1 = *(ushort *)((long)param_2 + 0x4a);
      }
      else {
        uVar1 = *(ushort *)((long)param_2 + 0x4a);
      }
    }
    *param_2 = param_3;
    *(ushort *)((long)param_2 + 0x4a) = uVar1 | 9;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_colorspace_set_gamma_854ea0(0x854ea0UL, (void *)static_cast<void (*)(long, int *, int)>(&lift_c_png_colorspace_set_gamma));
