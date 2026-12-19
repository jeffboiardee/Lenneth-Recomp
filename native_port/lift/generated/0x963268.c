#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_transform_info @ 0x963268

void lift_c_png_read_transform_info(long param_1,uint *param_2) LIFT_C_LABEL("png_read_transform_info");
void lift_c_png_read_transform_info(long param_1,uint *param_2)

{
  uint uVar1;
  byte bVar2;
  undefined2 uVar3;
  byte bVar4;
  ulong uVar5;
  long lVar6;
  undefined1 uVar7;
  uint uVar8;
  byte bVar9;
  
  uVar1 = *(uint *)(param_1 + 0x16c);
  if ((uVar1 >> 0xc & 1) == 0) {
    bVar9 = (byte)param_2[9];
LAB_00963280:
    if ((uVar1 >> 7 & 1) != 0) {
LAB_00963284:
      uVar3 = *(undefined2 *)(param_1 + 0x2c8);
      *(undefined8 *)((long)param_2 + 0xca) = *(undefined8 *)(param_1 + 0x2c0);
      *(undefined2 *)((long)param_2 + 0xd2) = uVar3;
    }
    param_2[0xd] = *(uint *)(param_1 + 0x510);
    if (bVar9 == 0x10) {
      if ((uVar1 >> 0x1a & 1) != 0) {
        bVar9 = 8;
        *(undefined1 *)(param_2 + 9) = 8;
      }
      if ((uVar1 >> 10 & 1) != 0) {
        bVar9 = 8;
        *(undefined1 *)(param_2 + 9) = 8;
      }
    }
  }
  else {
    if (*(byte *)((long)param_2 + 0x25) != 3) {
      if ((*(short *)(param_1 + 0x2a8) != 0) && ((uVar1 >> 0x19 & 1) != 0)) {
        *(byte *)((long)param_2 + 0x25) = *(byte *)((long)param_2 + 0x25) | 4;
      }
      bVar9 = (byte)param_2[9];
      if (bVar9 < 8) {
        bVar9 = 8;
        *(undefined1 *)(param_2 + 9) = 8;
      }
      *(undefined2 *)((long)param_2 + 0x22) = 0;
      goto LAB_00963280;
    }
    lVar6 = *(long *)(param_1 + 0x298);
    uVar7 = 6;
    if (*(short *)(param_1 + 0x2a8) == 0) {
      uVar7 = 2;
    }
    *(undefined2 *)((long)param_2 + 0x22) = 0;
    *(undefined1 *)((long)param_2 + 0x25) = uVar7;
    *(undefined1 *)(param_2 + 9) = 8;
    if (lVar6 == 0) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"Palette is NULL in indexed image");
    }
    if ((uVar1 >> 7 & 1) != 0) {
      bVar9 = 8;
      goto LAB_00963284;
    }
    bVar9 = 8;
    param_2[0xd] = *(uint *)(param_1 + 0x510);
  }
  if ((uVar1 >> 0xe & 1) != 0) {
    *(byte *)((long)param_2 + 0x25) = *(byte *)((long)param_2 + 0x25) | 2;
  }
  if ((uVar1 & 0x600000) != 0) {
    *(byte *)((long)param_2 + 0x25) = *(byte *)((long)param_2 + 0x25) & 0xfd;
  }
  if ((((uVar1 >> 6 & 1) == 0) || ((*(byte *)((long)param_2 + 0x25) & 0xfb) != 2)) ||
     (*(long *)(param_1 + 0x3c0) == 0)) {
    if (((uVar1 >> 9 & 1) != 0) && (bVar9 == 8)) goto LAB_009633b0;
LAB_009632f0:
    uVar8 = (uint)*(byte *)((long)param_2 + 0x25);
    if (((uVar1 >> 2 & 1) != 0) && (bVar9 < 8)) {
      bVar9 = 8;
      *(undefined1 *)(param_2 + 9) = 8;
    }
    if (*(byte *)((long)param_2 + 0x25) == 3) goto LAB_009633d0;
LAB_00963308:
    if ((uVar8 >> 1 & 1) == 0) goto LAB_009633d0;
    bVar4 = 3;
    *(undefined1 *)((long)param_2 + 0x29) = 3;
  }
  else {
    if ((bVar9 != 8) || (*(undefined1 *)((long)param_2 + 0x25) = 3, (uVar1 >> 9 & 1) == 0))
    goto LAB_009632f0;
LAB_009633b0:
    uVar8 = (uint)*(byte *)((long)param_2 + 0x25);
    if (uVar8 != 3) {
      *(undefined1 *)(param_2 + 9) = 0x10;
      bVar9 = 0x10;
      if (uVar8 == 3) goto LAB_009633d0;
      goto LAB_00963308;
    }
    bVar9 = 8;
LAB_009633d0:
    bVar4 = 1;
    *(undefined1 *)((long)param_2 + 0x29) = 1;
  }
  if ((uVar1 >> 0x12 & 1) != 0) {
    uVar8 = uVar8 & 0xfffffffb;
    *(undefined2 *)((long)param_2 + 0x22) = 0;
    *(char *)((long)param_2 + 0x25) = (char)uVar8;
  }
  if ((uVar8 >> 2 & 1) != 0) {
    bVar4 = bVar4 + 1;
    *(byte *)((long)param_2 + 0x29) = bVar4;
  }
  if (((uVar1 >> 0xf & 1) != 0) && ((uVar8 & 0xfffffffd) == 0)) {
    bVar4 = bVar4 + 1;
    *(byte *)((long)param_2 + 0x29) = bVar4;
    if ((uVar1 >> 0x18 & 1) != 0) {
      *(byte *)((long)param_2 + 0x25) = (byte)uVar8 | 4;
    }
  }
  if ((uVar1 >> 0x14 & 1) != 0) {
    bVar2 = *(byte *)(param_1 + 0x160);
    if (bVar9 < bVar2) {
      *(byte *)(param_2 + 9) = bVar2;
      bVar9 = bVar2;
    }
    bVar2 = *(byte *)(param_1 + 0x161);
    if (bVar4 < bVar2) {
      *(byte *)((long)param_2 + 0x29) = bVar2;
      uVar1 = *param_2;
      bVar2 = (char)param_2[9] * bVar2;
      *(byte *)((long)param_2 + 0x2a) = bVar2;
      goto joined_r0x00963474;
    }
  }
  bVar2 = bVar9 * bVar4;
  uVar1 = *param_2;
  *(byte *)((long)param_2 + 0x2a) = bVar2;
joined_r0x00963474:
  if (bVar2 < 8) {
    uVar5 = (ulong)uVar1 * (ulong)bVar2 + 7 >> 3;
    *(ulong *)(param_2 + 4) = uVar5;
    *(ulong *)(param_1 + 0x288) = uVar5;
    return;
  }
  lVar6 = (ulong)uVar1 * (ulong)(bVar2 >> 3);
  *(long *)(param_2 + 4) = lVar6;
  *(long *)(param_1 + 0x288) = lVar6;
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_transform_info_863268(0x863268UL, (void *)static_cast<void (*)(long, uint *)>(&lift_c_png_read_transform_info));
