#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_009848d0(long param_1) LIFT_C_LABEL("FUN_009848d0");
// jpeg_start_decompress @ 0x9849e8

undefined8 lift_c_jpeg_start_decompress(long *param_1) LIFT_C_LABEL("jpeg_start_decompress");
undefined8 lift_c_jpeg_start_decompress(long *param_1)

{
  int iVar1;
  uint uVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  long lVar5;
  
  iVar1 = *(int *)((long)param_1 + 0x24);
  if (iVar1 == 0xca) {
    jinit_master_decompress();
    if ((int)param_1[0xb] != 0) {
      *(undefined4 *)((long)param_1 + 0x24) = 0xcf;
      return 1;
    }
    *(undefined4 *)((long)param_1 + 0x24) = 0xcb;
  }
  else if (iVar1 != 0xcb) {
    if (iVar1 != 0xcc) {
      lVar5 = *param_1;
      *(int *)(lVar5 + 0x2c) = iVar1;
      *(undefined4 *)(lVar5 + 0x28) = 0x15;
      lift_icall((void *)(*param_1), (void *)param_1);
    }
    uVar3 = (decltype(uVar3))FUN_009848d0((long)(param_1));
    return uVar3;
  }
  if (*(int *)(param_1[0x4c] + 0x20) == 0) {
LAB_00984acc:
    *(undefined4 *)((long)param_1 + 0xb4) = *(undefined4 *)((long)param_1 + 0xac);
    uVar3 = (decltype(uVar3))FUN_009848d0((long)(param_1));
    return uVar3;
  }
  puVar4 = (undefined8 *)param_1[2];
  do {
    if (puVar4 != (undefined8 *)0x0) {
      lift_fcall((unsigned long)(*puVar4), param_1);
    }
    do {
      uVar2 = lift_icall((void *)(param_1[0x4c]), param_1);
      if (uVar2 == 0) {
        return 0;
      }
      if (uVar2 == 2) goto LAB_00984acc;
      puVar4 = (undefined8 *)param_1[2];
    } while (puVar4 == (undefined8 *)0x0);
    if ((uVar2 & 0xfffffffd) == 1) {
      lVar5 = puVar4[1];
      puVar4[1] = (undefined8)(lVar5 + 1);
      if ((long)puVar4[2] <= lVar5 + 1) {
        puVar4[2] = (undefined8)(puVar4[2] + (ulong)*(uint *)(param_1 + 0x36));
      }
    }
  } while( true );
}

static lift_fn_register lift_reg_lift_c_jpeg_start_decompress_8849e8(0x8849e8UL, (void *)static_cast<undefined8 (*)(long *)>(&lift_c_jpeg_start_decompress));
