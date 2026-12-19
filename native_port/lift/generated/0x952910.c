#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_fp_number @ 0x952910

bool lift_c_png_check_fp_number(long param_1,ulong param_2,uint *param_3,ulong *param_4) LIFT_C_LABEL("png_check_fp_number");
bool lift_c_png_check_fp_number(long param_1,ulong param_2,uint *param_3,ulong *param_4)

{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar2 = *param_3;
  for (uVar3 = *param_4; uVar3 < param_2; uVar3 = uVar3 + 1) {
    switch(*(undefined1 *)(param_1 + uVar3)) {
    case 0x2b:
      iVar1 = 4;
      uVar5 = 0x44;
      uVar4 = 4;
      break;
    default:
      goto switchD_0095296c_caseD_2c;
    case 0x2d:
      uVar5 = 0xc4;
      iVar1 = 4;
      uVar4 = 0x84;
      break;
    case 0x2e:
      uVar5 = 0x50;
      iVar1 = 0x10;
      uVar4 = 0x10;
      break;
    case 0x30:
      uVar5 = 0x48;
      iVar1 = 8;
      uVar4 = 8;
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      uVar5 = 0x148;
      iVar1 = 8;
      uVar4 = 0x108;
      break;
    case 0x45:
    case 0x65:
      uVar5 = 0x60;
      iVar1 = 0x20;
      uVar4 = 0x20;
    }
    switch((uVar2 & 3) + iVar1) {
    case 4:
      if ((uVar2 & 0x3c) != 0) goto switchD_0095296c_caseD_2c;
      uVar2 = uVar2 | uVar4;
      break;
    default:
      goto switchD_0095296c_caseD_2c;
    case 6:
      if ((uVar2 & 0x3c) != 0) goto switchD_0095296c_caseD_2c;
      uVar2 = uVar2 | 4;
      break;
    case 8:
      if ((uVar2 >> 4 & 1) != 0) {
        uVar2 = uVar2 & 0x1c0 | 0x11;
      }
      uVar2 = uVar2 | uVar5;
      break;
    case 9:
      uVar2 = uVar2 | 0x40 | uVar4;
      break;
    case 10:
      uVar2 = uVar2 | 0x48;
      break;
    case 0x10:
      if ((uVar2 >> 4 & 1) != 0) goto switchD_0095296c_caseD_2c;
      if ((uVar2 >> 3 & 1) == 0) {
        uVar2 = uVar2 & 0x1c0 | 1 | uVar4;
      }
      else {
        uVar2 = uVar2 | uVar4;
      }
      break;
    case 0x20:
    case 0x21:
      if ((uVar2 >> 3 & 1) == 0) goto LAB_0095294c;
      uVar2 = uVar2 & 0x1c0 | 2;
    }
  }
switchD_0095296c_caseD_2c:
LAB_0095294c:
  *param_3 = uVar2;
  *param_4 = uVar3;
  return (uVar2 & 8) != 0;
}

static lift_fn_register lift_reg_lift_c_png_check_fp_number_852910(0x852910UL, (void *)static_cast<bool (*)(long, ulong, uint *, ulong *)>(&lift_c_png_check_fp_number));
