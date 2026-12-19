#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00985204(long param_1) LIFT_C_LABEL("FUN_00985204");
extern "C" void FUN_0098523c(long *param_1) LIFT_C_LABEL("FUN_0098523c");
extern "C" void FUN_00985298(long *param_1) LIFT_C_LABEL("FUN_00985298");
extern "C" undefined8 FUN_00985774(long *param_1) LIFT_C_LABEL("FUN_00985774");
// jinit_input_controller @ 0x986210

void lift_c_jinit_input_controller(long param_1) LIFT_C_LABEL("jinit_input_controller");
void lift_c_jinit_input_controller(long param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,0,0x30);
  *(undefined8 **)(param_1 + 0x260) = puVar1;
  *(undefined4 *)(puVar1 + 4) = 0;
  *puVar1 = (undefined8)(lift_code_addr((const void *)FUN_00985774));
  *(undefined4 *)((long)puVar1 + 0x24) = 0;
  puVar1[1] = (undefined8)(lift_code_addr((const void *)FUN_0098523c));
  puVar1[2] = (undefined8)(lift_code_addr((const void *)FUN_00985298));
  puVar1[3] = (undefined8)(lift_code_addr((const void *)FUN_00985204));
  *(undefined4 *)(puVar1 + 5) = 1;
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_input_controller_886210(0x886210UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_input_controller));
