#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009508a8(undefined8 param_1,long param_2,undefined8 param_3,ulong param_4,
                 undefined8 param_5) LIFT_C_LABEL("FUN_009508a8");
// png_icc_check_header @ 0x9520ec

undefined8
lift_c_png_icc_check_header
          (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,byte *param_5,
          uint param_6) LIFT_C_LABEL("png_icc_check_header");
undefined8
lift_c_png_icc_check_header
          (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,byte *param_5,
          uint param_6)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  uint uVar4;
  char *pcVar5;
  
  uVar4 = (uint)param_5[1] * 0x10000 + (uint)*param_5 * 0x1000000 + (uint)param_5[3] +
          (uint)param_5[2] * 0x100;
  if (uVar4 != param_4) {
    uVar3 = (decltype(uVar3))FUN_009508a8();
    return uVar3;
  }
  if ((3 < param_5[8]) && ((uVar4 & 3) != 0)) {
    pcVar5 = (char *)("invalid length");
    goto LAB_009522fc;
  }
  uVar1 = (uint)param_5[0x81] * 0x10000 + (uint)param_5[0x80] * 0x1000000 + (uint)param_5[0x83] +
          (uint)param_5[0x82] * 0x100;
  if ((0x1555554a < uVar1) || (uVar4 < uVar1 * 0xc + 0x84)) {
    pcVar5 = (char *)("tag count too large");
    uVar4 = uVar1;
    goto LAB_009522fc;
  }
  uVar4 = (uint)param_5[0x41] * 0x10000 + (uint)param_5[0x40] * 0x1000000 + (uint)param_5[0x43] +
          (uint)param_5[0x42] * 0x100;
  if (0xfffe < uVar4) {
    pcVar5 = (char *)("invalid rendering intent");
    goto LAB_009522fc;
  }
  if (3 < uVar4) {
    FUN_009508a8((undefined8)(param_1), (long)(0), (undefined8)(param_3), (ulong)(uVar4), (undefined8)("intent outside defined range"));
  }
  uVar4 = (uint)param_5[0x25] * 0x10000 + (uint)param_5[0x24] * 0x1000000 + (uint)param_5[0x27] +
          (uint)param_5[0x26] * 0x100;
  if (uVar4 != 0x61637370) {
    pcVar5 = (char *)("invalid signature");
    goto LAB_009522fc;
  }
  iVar2 = memcmp(param_5 + 0x44,&DAT_00a65440,0xc);
  if (iVar2 != 0) {
    FUN_009508a8((undefined8)(param_1), (long)(0), (undefined8)(param_3), (ulong)(0), (undefined8)("PCS illuminant is not D50"));
  }
  uVar4 = (uint)param_5[0x11] * 0x10000 + (uint)param_5[0x10] * 0x1000000 + (uint)param_5[0x13] +
          (uint)param_5[0x12] * 0x100;
  if (uVar4 == 0x47524159) {
    if ((param_6 >> 1 & 1) != 0) {
      pcVar5 = (char *)("Gray color space not permitted on RGB PNG");
      uVar4 = 0x47524159;
      goto LAB_009522fc;
    }
  }
  else {
    if (uVar4 != 0x52474220) {
      pcVar5 = (char *)("invalid ICC profile color space");
      goto LAB_009522fc;
    }
    if ((param_6 >> 1 & 1) == 0) {
      pcVar5 = (char *)("RGB color space not permitted on grayscale PNG");
      uVar4 = 0x52474220;
      goto LAB_009522fc;
    }
  }
  uVar4 = (uint)param_5[0xd] * 0x10000 + (uint)param_5[0xc] * 0x1000000 + (uint)param_5[0xf] +
          (uint)param_5[0xe] * 0x100;
  if (uVar4 == 0x6e6d636c) {
    FUN_009508a8((undefined8)(param_1), (long)(0), (undefined8)(param_3), (ulong)(0x6e6d636c), (undefined8)("unexpected NamedColor ICC profile class"));
  }
  else if (uVar4 < 0x6e6d636d) {
    if (uVar4 == 0x6c696e6b) {
      pcVar5 = (char *)("unexpected DeviceLink ICC profile class");
      uVar4 = 0x6c696e6b;
      goto LAB_009522fc;
    }
    if (uVar4 != 0x6d6e7472) {
      if (uVar4 == 0x61627374) {
        pcVar5 = (char *)("invalid embedded Abstract ICC profile");
        uVar4 = 0x61627374;
        goto LAB_009522fc;
      }
      goto LAB_00952408;
    }
  }
  else if (((uVar4 != 0x73636e72) && (uVar4 != 0x73706163)) && (uVar4 != 0x70727472)) {
LAB_00952408:
    FUN_009508a8((undefined8)(param_1), (long)(0), (undefined8)(param_3), (ulong)(uVar4), (undefined8)("unrecognized ICC profile class"));
  }
  uVar4 = (uint)param_5[0x15] * 0x10000 + (uint)param_5[0x14] * 0x1000000 + (uint)param_5[0x17] +
          (uint)param_5[0x16] * 0x100;
  if ((uVar4 == 0x4c616220) || (uVar4 == 0x58595a20)) {
    return 1;
  }
  pcVar5 = (char *)("unexpected ICC PCS encoding");
LAB_009522fc:
  uVar3 = (decltype(uVar3))FUN_009508a8((undefined8)(param_1), (long)(param_2), (undefined8)(param_3), (ulong)(uVar4), (undefined8)(pcVar5));
  return uVar3;
}

static lift_fn_register lift_reg_lift_c_png_icc_check_header_8520ec(0x8520ecUL, (void *)static_cast<undefined8 (*)(undefined8, undefined8, undefined8, uint, byte *, uint)>(&lift_c_png_icc_check_header));
