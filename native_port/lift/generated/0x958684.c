#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00957ed8(ulong param_1,undefined1 *param_2,long param_3) LIFT_C_LABEL("FUN_00957ed8");
// png_chunk_warning @ 0x958684

void lift_c_png_chunk_warning(long param_1,undefined1 *param_2) LIFT_C_LABEL("png_chunk_warning");
void lift_c_png_chunk_warning(long param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined1 auStack_e0 [216];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  puVar1 = (undefined1 *)(param_2);
  if (param_1 != 0) {
    puVar1 = (undefined1 *)(auStack_e0);
    FUN_00957ed8((ulong)(*(undefined4 *)(param_1 + 0x250)), (undefined1 *)(puVar1), (long)(param_2));
  }
  png_warning(param_1,puVar1);
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_chunk_warning_858684(0x858684UL, (void *)static_cast<void (*)(long, undefined1 *)>(&lift_c_png_chunk_warning));
