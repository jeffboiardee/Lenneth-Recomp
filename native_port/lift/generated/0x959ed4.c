#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_png_struct @ 0x959ed4

void lift_c_png_destroy_png_struct(void *param_1) LIFT_C_LABEL("png_destroy_png_struct");
void lift_c_png_destroy_png_struct(void *param_1)

{
  undefined1 auStack_568 [1376];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_1 != (void *)0x0) {
    memcpy(auStack_568,param_1,0x560);
    memset(param_1,0,0x560);
    png_free(auStack_568,param_1);
    png_free_jmpbuf(auStack_568);
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_destroy_png_struct_859ed4(0x859ed4UL, (void *)static_cast<void (*)(void *)>(&lift_c_png_destroy_png_struct));
