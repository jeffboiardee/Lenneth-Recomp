#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009508a8(undefined8 param_1,long param_2,undefined8 param_3,ulong param_4,
                 undefined8 param_5) LIFT_C_LABEL("FUN_009508a8");
// png_colorspace_set_sRGB @ 0x9553b0

undefined8 lift_c_png_colorspace_set_sRGB(undefined8 param_1,undefined8 *param_2,uint param_3) LIFT_C_LABEL("png_colorspace_set_sRGB");
undefined8 lift_c_png_colorspace_set_sRGB(undefined8 param_1,undefined8 *param_2,uint param_3)

{
  int iVar1;
  undefined8 uVar2;
  ushort uVar3;
  undefined4 local_4;
  
  uVar3 = *(ushort *)((long)param_2 + 0x4a);
  if ((short)uVar3 < 0) {
    return 0;
  }
  if (3 < param_3) {
    uVar2 = (decltype(uVar2))FUN_009508a8((undefined8)(param_1), (long)(param_2), (undefined8)(&DAT_00a65e28), (ulong)(param_3), (undefined8)("invalid sRGB rendering intent"));
    return uVar2;
  }
  if (((uVar3 >> 2 & 1) != 0) && (*(ushort *)(param_2 + 9) != param_3)) {
    uVar2 = (decltype(uVar2))FUN_009508a8((undefined8)(param_1), (long)(param_2), (undefined8)(&DAT_00a65e28), (ulong)(param_3), (undefined8)("inconsistent rendering intents"));
    return uVar2;
  }
  if ((uVar3 >> 5 & 1) != 0) {
    png_benign_error(param_1,"duplicate sRGB information ignored");
    return 0;
  }
  if (((uVar3 >> 1 & 1) != 0) &&
     (((((200 < *(int *)((long)param_2 + 0x1c) - 0x79c2U || (200 < *(int *)(param_2 + 4) - 0x8020U))
        || (200 < *(int *)((long)param_2 + 4) - 0xf99cU)) ||
       ((200 < *(int *)(param_2 + 1) - 0x8084U || (200 < *(int *)((long)param_2 + 0xc) - 0x74ccU))))
      || ((200 < *(int *)(param_2 + 2) - 0xe9fcU ||
          ((200 < *(int *)((long)param_2 + 0x14) - 0x3a34U ||
           (200 < *(int *)(param_2 + 3) - 0x170cU)))))))) {
    png_chunk_report(param_1,"cHRM chunk does not match sRGB",2);
    uVar3 = *(ushort *)((long)param_2 + 0x4a);
  }
  if ((uVar3 & 1) != 0) {
    iVar1 = png_muldiv(&local_4,*(undefined4 *)param_2,100000,0xb18f);
    if ((iVar1 == 0) || (iVar1 = png_gamma_significant(local_4), iVar1 != 0)) {
      png_chunk_report(param_1,"gamma value does not match sRGB",2);
      uVar3 = *(ushort *)((long)param_2 + 0x4a);
    }
    else {
      uVar3 = *(ushort *)((long)param_2 + 0x4a);
    }
  }
  *(short *)(param_2 + 9) = (short)param_3;
  *param_2 = (undefined8)(lift_load(&DAT_00955638, 0, 8));
  param_2[1] = (undefined8)(lift_load(&DAT_00955640, 0, 8));
  param_2[2] = (undefined8)(lift_load(&DAT_00955648, 0, 8));
  param_2[3] = (undefined8)(lift_load(&DAT_00955650, 0, 8));
  param_2[4] = (undefined8)(lift_load(&DAT_00955658, 0, 8));
  param_2[5] = (undefined8)(lift_load(&DAT_00955660, 0, 8));
  param_2[6] = (undefined8)(lift_load(&DAT_00955668, 0, 8));
  param_2[7] = (undefined8)(lift_load(&DAT_00955670, 0, 8));
  param_2[8] = (undefined8)(lift_load(&DAT_00955678, 0, 8));
  *(ushort *)((long)param_2 + 0x4a) = uVar3 | 0xe7;
  return 1;
}

static lift_fn_register lift_reg_lift_c_png_colorspace_set_sRGB_8553b0(0x8553b0UL, (void *)static_cast<undefined8 (*)(undefined8, undefined8 *, uint)>(&lift_c_png_colorspace_set_sRGB));
