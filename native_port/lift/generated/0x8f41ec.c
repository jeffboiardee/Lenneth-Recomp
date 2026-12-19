#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_GlyphLoader_Done @ 0x8f41ec

void FT_GlyphLoader_Done(undefined8 *param_1)

{
  undefined8 uVar1;
  
  if (param_1 == (undefined8 *)0x0) {
    return;
  }
  uVar1 = *param_1;
  FT_GlyphLoader_Reset();
  ft_mem_free(uVar1,param_1);
  return;
}


static lift_fn_register lift_reg_FT_GlyphLoader_Done(0x7f41ecUL, (void *)static_cast<void (*)(undefined8 *)>(&FT_GlyphLoader_Done));
