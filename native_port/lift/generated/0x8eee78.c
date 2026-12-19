#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Done_FreeType @ 0x8eee78

undefined8 FT_Done_FreeType(undefined8 *param_1)

{
  undefined8 uVar1;
  void *__ptr;
  
  uVar1 = 0x21;
  if (param_1 != (undefined8 *)0x0) {
    __ptr = (void *)*param_1;
    FT_Done_Library();
    FT_Done_Memory(__ptr);
    uVar1 = 0;
  }
  return uVar1;
}


static lift_fn_register lift_reg_FT_Done_FreeType(0x7eee78UL, (void *)static_cast<undefined8 (*)(undefined8 *)>(&FT_Done_FreeType));
