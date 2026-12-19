#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addSpriteData @ 0x4b4740

/* ScrollModule_addSpriteData(FSprite*) */

void __thiscall ScrollModule_addSpriteData(ScrollModule *self,FSprite *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  FSprite *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x68));
  local_30 = (FSprite *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x70)) {
    lift_vector_push_back<FSprite*>((void *)(((unsigned char *)self) + 0x60),&local_30);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x68) = puVar1 + 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addSpriteData(0x3b4740UL, (void *)static_cast<void (*)(ScrollModule *, FSprite *)>(&ScrollModule_addSpriteData));
