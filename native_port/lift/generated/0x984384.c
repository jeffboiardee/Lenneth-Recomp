#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_consume_input @ 0x984384

int lift_c_jpeg_consume_input(long *param_1) LIFT_C_LABEL("jpeg_consume_input");
int lift_c_jpeg_consume_input(long *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  long lVar5;
  
  switch(*(undefined4 *)((long)param_1 + 0x24)) {
  case 200:
    break;
  case 0xc9:
    goto switchD_009843ec_caseD_c9;
  case 0xca:
    return 1;
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
  case 0xd2:
    iVar3 = lift_icall((void *)(param_1[0x4c]), param_1);
    return iVar3;
  default:
    lVar5 = *param_1;
    *(undefined4 *)(lVar5 + 0x2c) = *(undefined4 *)((long)param_1 + 0x24);
    *(undefined4 *)(lVar5 + 0x28) = 0x15;
    lift_icall((void *)(*param_1), param_1);
    return 0;
  }
  lift_icall((void *)(param_1[0x4c] + 8), param_1);
  lift_icall((void *)(param_1[5] + 0x10), param_1);
  *(undefined4 *)((long)param_1 + 0x24) = 0xc9;
switchD_009843ec_caseD_c9:
  iVar3 = lift_icall((void *)(param_1[0x4c]), param_1);
  if (iVar3 != 1) {
    return iVar3;
  }
  iVar3 = (int)param_1[7];
  if (iVar3 != 3) {
    if (iVar3 == 4) {
      if ((*(int *)((long)param_1 + 0x184) == 0) || ((char)param_1[0x31] == '\0')) {
        *(undefined4 *)((long)param_1 + 0x3c) = 4;
      }
      else {
        if ((char)param_1[0x31] != '\x02') {
          lVar5 = *param_1;
          *(undefined4 *)(lVar5 + 0x28) = 0x74;
          *(uint *)(lVar5 + 0x2c) = (uint)*(byte *)(param_1 + 0x31);
          lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
        }
        *(undefined4 *)((long)param_1 + 0x3c) = 5;
      }
      *(undefined4 *)(param_1 + 8) = 4;
    }
    else if (iVar3 == 1) {
      *(undefined4 *)((long)param_1 + 0x3c) = 1;
      *(undefined4 *)(param_1 + 8) = 1;
    }
    else {
      *(undefined4 *)((long)param_1 + 0x3c) = 0;
      *(undefined4 *)(param_1 + 8) = 0;
    }
    goto LAB_00984458;
  }
  piVar4 = (int *)param_1[0x26];
  iVar3 = *piVar4;
  iVar1 = piVar4[0x18];
  iVar2 = piVar4[0x30];
  if ((iVar3 != 1 || iVar1 != 2) || (iVar2 != 3)) {
    if ((iVar3 != 1 || iVar1 != 0x22) || (iVar2 != 0x23)) {
      if ((iVar1 == 0x47 && iVar3 == 0x52) && (iVar2 == 0x42)) {
LAB_00984670:
        *(undefined4 *)((long)param_1 + 0x3c) = 2;
      }
      else {
        if ((iVar1 != 0x67 || iVar3 != 0x72) || (iVar2 != 0x62)) {
          if ((int)param_1[0x2f] == 0) {
            if (*(int *)((long)param_1 + 0x184) == 0) {
              lVar5 = *param_1;
              *(int *)(lVar5 + 0x30) = iVar1;
              *(int *)(lVar5 + 0x2c) = iVar3;
              *(int *)(lVar5 + 0x34) = iVar2;
              *(undefined4 *)(lVar5 + 0x28) = 0x71;
              lift_icall((void *)(lVar5 + 8), param_1,1);
            }
            else {
              if ((char)param_1[0x31] == '\0') goto LAB_00984670;
              if ((char)param_1[0x31] != '\x01') {
                lVar5 = *param_1;
                *(undefined4 *)(lVar5 + 0x28) = 0x74;
                *(uint *)(lVar5 + 0x2c) = (uint)*(byte *)(param_1 + 0x31);
                lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
                *(undefined4 *)((long)param_1 + 0x3c) = 3;
                goto LAB_009845c8;
              }
            }
          }
          goto LAB_00984664;
        }
        *(undefined4 *)((long)param_1 + 0x3c) = 6;
      }
    }
    else {
      *(undefined4 *)((long)param_1 + 0x3c) = 7;
    }
  }
  else {
LAB_00984664:
    *(undefined4 *)((long)param_1 + 0x3c) = 3;
  }
LAB_009845c8:
  *(undefined4 *)(param_1 + 8) = 2;
LAB_00984458:
  *(undefined4 *)((long)param_1 + 100) = 1;
  *(undefined4 *)(param_1 + 0xd) = 1;
  *(undefined4 *)((long)param_1 + 0x74) = 1;
  *(undefined4 *)((long)param_1 + 0x44) = *(undefined4 *)((long)param_1 + 0x22c);
  *(undefined4 *)(param_1 + 9) = *(undefined4 *)((long)param_1 + 0x22c);
  *(undefined4 *)(param_1 + 0xf) = 0x100;
  param_1[10] = 0x3ff0000000000000;
  *(undefined4 *)(param_1 + 0xb) = 0;
  *(undefined4 *)((long)param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)((long)param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 0xe) = 2;
  param_1[0x14] = 0;
  *(undefined4 *)((long)param_1 + 0x7c) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)((long)param_1 + 0x84) = 0;
  *(undefined4 *)((long)param_1 + 0x24) = 0xca;
  return 1;
}

static lift_fn_register lift_reg_lift_c_jpeg_consume_input_884384(0x884384UL, (void *)static_cast<int (*)(long *)>(&lift_c_jpeg_consume_input));
