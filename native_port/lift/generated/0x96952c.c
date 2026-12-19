#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_cHRM @ 0x96952c

void lift_c_png_handle_cHRM(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_cHRM");
void lift_c_png_handle_cHRM(long param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  ushort uVar6;
  bool bVar7;
  int iVar8;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  byte local_28;
  byte local_27;
  byte local_26;
  byte local_25;
  byte local_24;
  byte local_23;
  byte local_22;
  byte local_21;
  byte local_20;
  byte local_1f;
  byte local_1e;
  byte local_1d;
  byte local_1c;
  byte local_1b;
  byte local_1a;
  byte local_19;
  byte local_18;
  byte local_17;
  byte local_16;
  byte local_15;
  byte local_14;
  byte local_13;
  byte local_12;
  byte local_11;
  byte local_10;
  byte local_f;
  byte local_e;
  byte local_d;
  byte local_c;
  byte local_b;
  byte local_a;
  byte local_9;
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) == 0) {
    if (param_3 == 0x20) {
      png_crc_read(param_1,&local_28);
      iVar8 = png_crc_finish(param_1,0);
      if (iVar8 == 0) {
        local_30 = (uint)local_27 * 0x10000 + (uint)local_28 * 0x1000000 + (uint)local_25 +
                   (uint)local_26 * 0x100;
        bVar7 = -1 < local_30;
        if (local_30 < 0) {
          local_30 = -1;
        }
        iVar8 = (uint)local_23 * 0x10000 + (uint)local_24 * 0x1000000 + (uint)local_21 +
                (uint)local_22 * 0x100;
        local_2c = iVar8;
        if (iVar8 < 0) {
          local_2c = -1;
        }
        iVar1 = (uint)local_1f * 0x10000 + (uint)local_20 * 0x1000000 + (uint)local_1d +
                (uint)local_1e * 0x100;
        local_48 = iVar1;
        if (iVar1 < 0) {
          local_48 = -1;
        }
        iVar2 = (uint)local_1b * 0x10000 + (uint)local_1c * 0x1000000 + (uint)local_19 +
                (uint)local_1a * 0x100;
        local_44 = iVar2;
        if (iVar2 < 0) {
          local_44 = -1;
        }
        iVar3 = (uint)local_17 * 0x10000 + (uint)local_18 * 0x1000000 + (uint)local_15 +
                (uint)local_16 * 0x100;
        local_40 = iVar3;
        if (iVar3 < 0) {
          local_40 = -1;
        }
        iVar4 = (uint)local_13 * 0x10000 + (uint)local_14 * 0x1000000 + (uint)local_11 +
                (uint)local_12 * 0x100;
        local_3c = iVar4;
        if (iVar4 < 0) {
          local_3c = -1;
        }
        iVar5 = (uint)local_f * 0x10000 + (uint)local_10 * 0x1000000 + (uint)local_d +
                (uint)local_e * 0x100;
        local_38 = iVar5;
        if (iVar5 < 0) {
          local_38 = -1;
        }
        local_34 = (uint)local_b * 0x10000 + (uint)local_c * 0x1000000 + (uint)local_9 +
                   (uint)local_a * 0x100;
        if (local_34 < 0) {
          local_34 = -1;
        }
        else if (-1 < iVar5 &&
                 (-1 < iVar4 &&
                 (-1 < iVar3 && (-1 < iVar2 && (-1 < iVar1 && (-1 < iVar8 && bVar7)))))) {
          uVar6 = *(ushort *)(param_1 + 0x55a);
          if (-1 < (short)uVar6) {
            if ((uVar6 >> 4 & 1) == 0) {
              *(ushort *)(param_1 + 0x55a) = uVar6 | 0x10;
              png_colorspace_set_chromaticities(param_1,param_1 + 0x510,&local_48,1);
              png_colorspace_sync(param_1,param_2);
            }
            else {
              *(ushort *)(param_1 + 0x55a) = uVar6 | 0x8000;
              png_colorspace_sync(param_1,param_2);
              png_chunk_benign_error(param_1,"duplicate");
            }
          }
          goto LAB_00969584;
        }
        png_chunk_benign_error(param_1,"invalid values");
      }
    }
    else {
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"invalid");
    }
  }
  else {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
  }
LAB_00969584:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_cHRM_86952c(0x86952cUL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_handle_cHRM));
