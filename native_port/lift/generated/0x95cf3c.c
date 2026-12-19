#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_read_struct_2 @ 0x95cf3c

long lift_c_png_create_read_struct_2(void) LIFT_C_LABEL("png_create_read_struct_2");
long lift_c_png_create_read_struct_2(void)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))png_create_png_struct();
  if (lVar1 != 0) {
    *(undefined4 *)(lVar1 + 0x164) = 0x8000;
    *(undefined4 *)(lVar1 + 0x4e0) = 0x2000;
    *(uint *)(lVar1 + 0x168) = *(uint *)(lVar1 + 0x168) | 0x300000;
    png_set_read_fn(lVar1,0,0);
  }
  return lVar1;
}

static lift_fn_register lift_reg_lift_c_png_create_read_struct_2_85cf3c(0x85cf3cUL, (void *)static_cast<long (*)()>(&lift_c_png_create_read_struct_2));
