#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_GlyphLoader_Reset @ 0x8f4168

void FT_GlyphLoader_Reset(undefined8 *param_1)

{
  undefined8 uVar1;
  
  uVar1 = *param_1;
  ft_mem_free(uVar1,param_1[4]);
  param_1[4] = 0;
  ft_mem_free(uVar1,param_1[5]);
  param_1[5] = 0;
  ft_mem_free(uVar1,param_1[6]);
  param_1[6] = 0;
  ft_mem_free(uVar1,param_1[8]);
  param_1[8] = 0;
  ft_mem_free(uVar1,param_1[0xb]);
  param_1[0xb] = 0;
  param_1[9] = 0;
  *(undefined4 *)(param_1 + 1) = 0;
  *(undefined4 *)((long)param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 2) = 0;
  FT_GlyphLoader_Rewind(param_1);
  return;
}


static lift_fn_register lift_reg_FT_GlyphLoader_Reset(0x7f4168UL, (void *)static_cast<void (*)(undefined8 *)>(&FT_GlyphLoader_Reset));
