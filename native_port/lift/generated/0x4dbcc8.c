#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DrawSyncCallback @ 0x4dbcc8

/* xpLibgpu_DrawSyncCallback(void (*)()) */

undefined8 xpLibgpu_DrawSyncCallback(_func_void *param_1)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_00c25ed8, 0, 8);
  *(_func_void **)&DAT_00c25ed8 = param_1;
  return uVar1;
}


static lift_fn_register lift_reg_xpLibgpu_DrawSyncCallback(0x3dbcc8UL, (void *)static_cast<undefined8 (*)(_func_void *)>(&xpLibgpu_DrawSyncCallback));
