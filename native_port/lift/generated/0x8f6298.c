#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Done_GlyphSlot @ 0x8f6298

void FT_Done_GlyphSlot(long param_1)

{
  long lVar1;
  undefined8 *puVar2;
  long lVar3;
  long lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  if (param_1 != 0) {
    lVar4 = *(long *)(param_1 + 8);
    lVar3 = *(long *)(lVar4 + 0x98);
    uVar6 = *(undefined8 *)(*(long *)(lVar4 + 0xb0) + 0x10);
    if (lVar3 != 0) {
      if (param_1 == lVar3) {
        *(undefined8 *)(lVar4 + 0x98) = *(undefined8 *)(param_1 + 0x10);
LAB_008f62f8:
        if (*(void **)(param_1 + 0x28) != (void *)0x0) {
          lift_icall((void *)(param_1 + 0x28));
          lVar4 = *(long *)(param_1 + 8);
        }
        puVar5 = (undefined8 *)(*(undefined8 **)(lVar4 + 0xb0));
        uVar7 = puVar5[2];
        if (*(void **)(puVar5[3] + 0x88) != (void *)0x0) {
          lift_icall((void *)(puVar5[3] + 0x88), param_1);
        }
        ft_glyphslot_free_bitmap(param_1);
        puVar2 = (undefined8 *)(*(undefined8 **)(param_1 + 0x128));
        if (puVar2 != (undefined8 *)0x0) {
          if (((uint)*(undefined8 *)*puVar5 >> 9 & 1) == 0) {
            FT_GlyphLoader_Done(*puVar2);
            puVar2 = (undefined8 *)(*(undefined8 **)(param_1 + 0x128));
            *puVar2 = (undefined8)(0);
          }
          ft_mem_free(uVar7,puVar2);
          *(undefined8 *)(param_1 + 0x128) = 0;
        }
        ft_mem_free(uVar6,param_1);
        return;
      }
      while( true ) {
        lVar1 = *(long *)(lVar3 + 0x10);
        if (lVar1 == 0) break;
        if (param_1 == lVar1) {
          *(undefined8 *)(lVar3 + 0x10) = *(undefined8 *)(param_1 + 0x10);
          goto LAB_008f62f8;
        }
        lVar3 = lVar1;
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_FT_Done_GlyphSlot(0x7f6298UL, (void *)static_cast<void (*)(long)>(&FT_Done_GlyphSlot));
