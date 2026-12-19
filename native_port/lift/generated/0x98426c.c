#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_CreateDecompress @ 0x98426c

void lift_c_jpeg_CreateDecompress(long *param_1,int param_2,long param_3) LIFT_C_LABEL("jpeg_CreateDecompress");
void lift_c_jpeg_CreateDecompress(long *param_1,int param_2,long param_3)

{
  long lVar1;
  long lVar2;
  
  param_1[1] = 0;
  if (param_2 != 0x5a) {
    lVar1 = *param_1;
    *(undefined4 *)(lVar1 + 0x2c) = 0x5a;
    *(undefined4 *)(lVar1 + 0x28) = 0xd;
    *(int *)(*param_1 + 0x30) = param_2;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  if (param_3 != 0x298) {
    lVar1 = *param_1;
    *(undefined4 *)(lVar1 + 0x2c) = 0x298;
    *(undefined4 *)(lVar1 + 0x28) = 0x16;
    *(int *)(*param_1 + 0x30) = (int)param_3;
    lift_icall((void *)(*param_1), param_1);
  }
  lVar2 = *param_1;
  lVar1 = param_1[3];
  memset(param_1,0,0x298);
  *param_1 = lVar2;
  param_1[3] = lVar1;
  *(undefined4 *)(param_1 + 4) = 1;
  jinit_memory_mgr(param_1);
  param_1[2] = 0;
  param_1[5] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  param_1[0x33] = 0;
  jinit_marker_reader(param_1);
  jinit_input_controller(param_1);
  *(undefined4 *)((long)param_1 + 0x24) = 200;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_CreateDecompress_88426c(0x88426cUL, (void *)static_cast<void (*)(long *, int, long)>(&lift_c_jpeg_CreateDecompress));
