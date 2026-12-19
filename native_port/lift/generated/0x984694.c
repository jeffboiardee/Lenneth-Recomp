#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_read_header @ 0x984694

int lift_c_jpeg_read_header(long *param_1,int param_2) LIFT_C_LABEL("jpeg_read_header");
int lift_c_jpeg_read_header(long *param_1,int param_2)

{
  int iVar1;
  undefined8 *puVar2;
  long lVar3;
  
  if (1 < *(int *)((long)param_1 + 0x24) - 200U) {
    lVar3 = *param_1;
    *(int *)(lVar3 + 0x2c) = *(int *)((long)param_1 + 0x24);
    *(undefined4 *)(lVar3 + 0x28) = 0x15;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  iVar1 = jpeg_consume_input(param_1);
  if (iVar1 != 2) {
    return iVar1;
  }
  if (param_2 != 0) {
    puVar2 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar2 + 5) = 0x35;
    lift_fcall((unsigned long)(*puVar2), param_1);
  }
  jpeg_abort(param_1);
  return 2;
}

static lift_fn_register lift_reg_lift_c_jpeg_read_header_884694(0x884694UL, (void *)static_cast<int (*)(long *, int)>(&lift_c_jpeg_read_header));
