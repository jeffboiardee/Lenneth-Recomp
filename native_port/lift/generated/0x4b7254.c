#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChFontTable @ 0x4b7254

/* FontCharResource_getChFontTable(unsigned int, unsigned int) */

long FontCharResource_getChFontTable(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_2 < 10) {
    uVar1 = param_2;
  }
  return (&DAT_00c24138)[uVar1] + 0x14;
}


static lift_fn_register lift_reg_FontCharResource_getChFontTable(0x3b7254UL, (void *)static_cast<long (*)(uint, uint)>(&FontCharResource_getChFontTable));
