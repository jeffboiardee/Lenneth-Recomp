#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00957ed8(ulong param_1,undefined1 *param_2,long param_3) LIFT_C_LABEL("FUN_00957ed8");
// png_chunk_error @ 0x95883c

void lift_c_png_chunk_error(long param_1,undefined1 *param_2) LIFT_C_LABEL("png_chunk_error");
void lift_c_png_chunk_error(long param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined1 auStack_e0 [216];
  undefined8 local_8;
  
  local_8 = *(undefined8 *)PTR___stack_chk_guard_00bc13f8;
  puVar1 = (undefined1 *)(param_2);
  if (param_1 != 0) {
    puVar1 = (undefined1 *)(auStack_e0);
    FUN_00957ed8((ulong)(*(undefined4 *)(param_1 + 0x250)), (undefined1 *)(puVar1), (long)(param_2));
  }
                    /* WARNING: Subroutine does not return */
  png_error(param_1,puVar1);
}

static lift_fn_register lift_reg_lift_c_png_chunk_error_85883c(0x85883cUL, (void *)static_cast<void (*)(long, undefined1 *)>(&lift_c_png_chunk_error));
