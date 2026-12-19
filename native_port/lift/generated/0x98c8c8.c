#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098c6ac(long *param_1,int param_2) LIFT_C_LABEL("FUN_0098c6ac");
// jpeg_std_error @ 0x98c8c8

void lift_c_jpeg_std_error(undefined8 *param_1) LIFT_C_LABEL("jpeg_std_error");
void lift_c_jpeg_std_error(undefined8 *param_1)

{
  *(undefined4 *)((long)param_1 + 0x7c) = 0;
  *param_1 = lift_code_addr(LAB_0098c89c);
  param_1[0x10] = 0;
  param_1[1] = lift_code_addr((const void *)FUN_0098c6ac);
  *(undefined4 *)(param_1 + 5) = 0;
  param_1[2] = lift_code_addr(LAB_0098c82c);
  param_1[3] = lift_code_addr(LAB_0098c738);
  param_1[4] = lift_code_addr(LAB_0098c728);
  param_1[0x11] = lift_load(&PTR_jpeg_std_message_table_00bc1138, 0, 8);
  param_1[0x13] = 0;
  *(undefined4 *)(param_1 + 0x12) = 0x7e;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)((long)param_1 + 0xa4) = 0;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_std_error_88c8c8(0x88c8c8UL, (void *)static_cast<void (*)(undefined8 *)>(&lift_c_jpeg_std_error));
