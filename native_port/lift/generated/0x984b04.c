#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_read_scanlines @ 0x984b04

int lift_c_jpeg_read_scanlines(long *param_1,undefined8 param_2,undefined4 param_3) LIFT_C_LABEL("jpeg_read_scanlines");
int lift_c_jpeg_read_scanlines(long *param_1,undefined8 param_2,undefined4 param_3)

{
  uint uVar1;
  long lVar2;
  undefined8 *puVar3;
  int local_4;
  
  if (*(int *)((long)param_1 + 0x24) != 0xcd) {
    lVar2 = *param_1;
    *(int *)(lVar2 + 0x2c) = *(int *)((long)param_1 + 0x24);
    *(undefined4 *)(lVar2 + 0x28) = 0x15;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  uVar1 = *(uint *)(param_1 + 0x15);
  if (*(uint *)((long)param_1 + 0x8c) <= uVar1) {
    lVar2 = *param_1;
    *(undefined4 *)(lVar2 + 0x28) = 0x7e;
    lift_icall((void *)(lVar2 + 8), param_1,0xffffffff);
    return 0;
  }
  puVar3 = (undefined8 *)param_1[2];
  if (puVar3 != (undefined8 *)0x0) {
    puVar3[2] = (undefined8)((ulong)*(uint *)((long)param_1 + 0x8c));
    puVar3[1] = (undefined8)((ulong)uVar1);
    lift_fcall((unsigned long)(*puVar3), param_1);
  }
  local_4 = 0;
  lift_icall((void *)(param_1[0x49] + 8), param_1,param_2,&local_4,param_3);
  *(int *)(param_1 + 0x15) = (int)param_1[0x15] + local_4;
  return local_4;
}

static lift_fn_register lift_reg_lift_c_jpeg_read_scanlines_884b04(0x884b04UL, (void *)static_cast<int (*)(long *, undefined8, undefined4)>(&lift_c_jpeg_read_scanlines));
