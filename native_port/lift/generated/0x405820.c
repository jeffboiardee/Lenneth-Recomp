#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releaseParts @ 0x405820

/* ss_Player_releaseParts() */

void __thiscall ss_Player_releaseParts(Player *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x290), self,1);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x520));
  if (puVar1 != *(undefined8 **)(((unsigned char *)self) + 0x528)) {
    do {
      puVar2 = (undefined8 *)(puVar1 + 1);
      cocos2d_Ref_release((Ref *)*puVar1);
      puVar1 = (undefined8 *)(puVar2);
    } while (puVar2 != *(undefined8 **)(((unsigned char *)self) + 0x528));
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x520));
  }
  *(undefined8 **)(((unsigned char *)self) + 0x528) = puVar1;
  return;
}


static lift_fn_register lift_reg_ss_Player_releaseParts(0x305820UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_releaseParts));
