#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_row @ 0x95d51c

void lift_c_png_read_row(long param_1,long param_2,long param_3) LIFT_C_LABEL("png_read_row");
void lift_c_png_read_row(long param_1,long param_2,long param_3)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  char *pcVar4;
  byte *__src;
  uint uVar5;
  long lVar6;
  uint local_18 [2];
  ulong local_10;
  byte local_8;
  char local_7;
  undefined1 local_6;
  byte local_5;
  
  if (param_1 == 0) {
    return;
  }
  if ((*(uint *)(param_1 + 0x168) >> 6 & 1) == 0) {
    png_read_start_row();
  }
  local_5 = *(byte *)(param_1 + 0x2b2);
  local_18[0] = *(uint *)(param_1 + 0x248);
  local_8 = *(byte *)(param_1 + 0x2af);
  local_7 = *(char *)(param_1 + 0x2b0);
  local_6 = *(undefined1 *)(param_1 + 0x2b3);
  if (local_5 < 8) {
    cVar3 = *(char *)(param_1 + 0x2ac);
    local_10 = (ulong)local_18[0] * (ulong)local_5 + 7 >> 3;
    uVar5 = *(uint *)(param_1 + 0x24c);
  }
  else {
    uVar5 = *(uint *)(param_1 + 0x24c);
    local_10 = (ulong)local_18[0] * (ulong)(local_5 >> 3);
    cVar3 = *(char *)(param_1 + 0x2ac);
  }
  if ((cVar3 != '\0') && ((*(uint *)(param_1 + 0x16c) >> 1 & 1) != 0)) {
    switch(*(undefined1 *)(param_1 + 0x2ad)) {
    case 0:
      if ((uVar5 & 7) != 0) {
joined_r0x0095d8b0:
        if (param_3 == 0) goto LAB_0095d5a8;
LAB_0095d82c:
        png_combine_row(param_1,param_3,1);
LAB_0095d5a8:
        png_read_finish_row(param_1);
        return;
      }
      break;
    case 1:
      if (((uVar5 & 7) != 0) || (*(uint *)(param_1 + 0x230) < 5)) goto joined_r0x0095d8b0;
      break;
    case 2:
      if ((uVar5 & 7) != 4) {
        if (param_3 == 0) goto LAB_0095d5a8;
        uVar5 = uVar5 >> 2;
joined_r0x0095d828:
        if ((uVar5 & 1) == 0) goto LAB_0095d5a8;
        goto LAB_0095d82c;
      }
      break;
    case 3:
      if (((uVar5 & 3) != 0) || (*(uint *)(param_1 + 0x230) < 3)) goto joined_r0x0095d8b0;
      break;
    case 4:
      if ((uVar5 & 3) != 2) {
        if (param_3 == 0) goto LAB_0095d5a8;
        uVar5 = uVar5 >> 1;
        goto joined_r0x0095d828;
      }
      break;
    case 5:
      if (((uVar5 & 1) != 0) || (*(uint *)(param_1 + 0x230) < 2)) goto joined_r0x0095d8b0;
      break;
    default:
      if ((uVar5 & 1) == 0) goto LAB_0095d5a8;
    }
  }
  if ((*(uint *)(param_1 + 0x164) >> 2 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Invalid attempt to read row data");
  }
  png_read_IDAT_data(param_1,*(undefined8 *)(param_1 + 0x260),local_10 + 1);
  __src = (byte *)(*(byte **)(param_1 + 0x260));
  if (*__src != 0) {
    if (4 < *__src) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"bad adaptive filter value");
    }
    png_read_filter_row(param_1,local_18,__src + 1,*(long *)(param_1 + 600) + 1);
    __src = (byte *)(*(byte **)(param_1 + 0x260));
  }
  memcpy(*(void **)(param_1 + 600),__src,local_10 + 1);
  if (((*(ulong *)(param_1 + 0x450) & 0xff00000004) == 0x4000000004) && ((local_8 >> 1 & 1) != 0)) {
    pcVar4 = (char *)(*(long *)(param_1 + 0x260) + 1);
    if (local_7 == '\b') {
      if (local_8 == 2) {
        lVar6 = 3;
      }
      else {
        lVar6 = 4;
        if (local_8 != 6) goto LAB_0095d650;
      }
      if (local_18[0] != 0) {
        uVar5 = 0;
        do {
          uVar5 = uVar5 + 1;
          *pcVar4 = pcVar4[1] + *pcVar4;
          pcVar4[2] = pcVar4[1] + pcVar4[2];
          pcVar4 = (char *)(pcVar4 + lVar6);
        } while (uVar5 != local_18[0]);
      }
    }
    else if (local_7 == '\x10') {
      if (local_8 == 2) {
        lVar6 = 6;
      }
      else {
        lVar6 = 8;
        if (local_8 != 6) goto LAB_0095d650;
      }
      if (local_18[0] != 0) {
        uVar5 = 0;
        do {
          uVar5 = uVar5 + 1;
          uVar1 = (uint)CONCAT11(pcVar4[2],pcVar4[3]) + (uint)CONCAT11(*pcVar4,pcVar4[1]) & 0xffff;
          uVar2 = (uint)CONCAT11(pcVar4[4],pcVar4[5]) + (uint)CONCAT11(pcVar4[2],pcVar4[3]) & 0xffff
          ;
          pcVar4[1] = (char)uVar1;
          *pcVar4 = (char)(uVar1 >> 8);
          pcVar4[5] = (char)uVar2;
          pcVar4[4] = (char)(uVar2 >> 8);
          pcVar4 = (char *)(pcVar4 + lVar6);
        } while (uVar5 != local_18[0]);
      }
    }
  }
LAB_0095d650:
  if (*(int *)(param_1 + 0x16c) != 0) {
    png_do_read_transformations(param_1,local_18);
  }
  if (*(byte *)(param_1 + 0x2b7) == 0) {
    *(byte *)(param_1 + 0x2b7) = local_5;
    if (*(byte *)(param_1 + 0x2b6) < local_5) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"sequential row overflow");
    }
  }
  else if (local_5 != *(byte *)(param_1 + 0x2b7)) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal sequential row size calculation error");
  }
  if ((*(char *)(param_1 + 0x2ac) == '\0') || ((*(uint *)(param_1 + 0x16c) >> 1 & 1) == 0)) {
    if (param_2 != 0) {
      png_combine_row(param_1,param_2,0xffffffff);
    }
    if (param_3 != 0) {
      png_combine_row(param_1,param_3,0xffffffff);
    }
  }
  else {
    if (*(byte *)(param_1 + 0x2ad) < 6) {
      png_do_read_interlace(local_18,*(long *)(param_1 + 0x260) + 1);
    }
    if (param_3 != 0) {
      png_combine_row(param_1,param_3,1);
    }
    if (param_2 != 0) {
      png_combine_row(param_1,param_2,0);
    }
  }
  png_read_finish_row(param_1);
  if (*(void **)(param_1 + 0x348) == (void *)0x0) {
    return;
  }
  lift_icall((void *)(param_1 + 0x348), param_1,*(undefined4 *)(param_1 + 0x24c),*(undefined1 *)(param_1 + 0x2ad));
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_row_85d51c(0x85d51cUL, (void *)static_cast<void (*)(long, long, long)>(&lift_c_png_read_row));
