#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChFontWidth @ 0x4b72f8

/* FontCharResource_getChFontWidth(unsigned int, unsigned int) */

undefined2 FontCharResource_getChFontWidth(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  
  uVar1 = 0;
  if (param_2 < 10) {
    uVar1 = param_2;
  }
  if (param_1 < 0x21) {
    param_1 = 0x20;
  }
  uVar6 = *(uint *)((&DAT_00c24138)[uVar1] + 4);
  uVar2 = 0x2e;
  if (param_1 != 0x30fb) {
    uVar2 = param_1;
  }
  if (uVar6 != 0) {
    uVar5 = 0;
    do {
      uVar4 = (uVar5 + uVar6) - 1 >> 1;
      puVar7 = (uint *)((&DAT_00c24138)[uVar1] + 0x14 + (ulong)uVar4 * 0x14);
      uVar3 = *puVar7;
      if (uVar3 <= uVar2) {
        if (uVar2 <= uVar3) {
          return (short)puVar7[3];
        }
        uVar5 = uVar4 + 1;
        uVar4 = uVar6;
      }
      uVar6 = uVar4;
    } while (uVar5 < uVar6);
  }
  return 0;
}


static lift_fn_register lift_reg_FontCharResource_getChFontWidth(0x3b72f8UL, (void *)static_cast<undefined2 (*)(uint, uint)>(&FontCharResource_getChFontWidth));
