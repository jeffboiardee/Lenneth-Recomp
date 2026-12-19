#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_00985774(long *param_1) LIFT_C_LABEL("FUN_00985774");
// FUN_00985204 @ 0x985204

void FUN_00985204(long param_1) LIFT_C_LABEL("FUN_00985204");
void FUN_00985204(long param_1)

{
  lift_icall((void *)(*(long *)(param_1 + 0x270) + 0x10), (param_1 + 0x270));
  **(undefined8 **)(param_1 + 0x260) = lift_code_addr((const void *)FUN_00985774);
  return;
}


static lift_fn_register lift_reg_FUN_00985204(0x885204UL, (void *)static_cast<void (*)(long)>(&FUN_00985204));
