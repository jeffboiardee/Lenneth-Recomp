#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_GlyphLoader_Rewind @ 0x8ef688

void FT_GlyphLoader_Rewind(long param_1)

{
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined2 *)(param_1 + 0x1a) = 0;
  *(undefined2 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x60) = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(param_1 + 0x68) = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(param_1 + 0x70) = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x78) = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(param_1 + 0x80) = *(undefined8 *)(param_1 + 0x38);
  *(undefined8 *)(param_1 + 0x88) = *(undefined8 *)(param_1 + 0x40);
  *(undefined8 *)(param_1 + 0x90) = *(undefined8 *)(param_1 + 0x48);
  *(undefined8 *)(param_1 + 0x98) = *(undefined8 *)(param_1 + 0x50);
  *(undefined8 *)(param_1 + 0xa0) = *(undefined8 *)(param_1 + 0x58);
  return;
}


static lift_fn_register lift_reg_FT_GlyphLoader_Rewind(0x7ef688UL, (void *)static_cast<void (*)(long)>(&FT_GlyphLoader_Rewind));
