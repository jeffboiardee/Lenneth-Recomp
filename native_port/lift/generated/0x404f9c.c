#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releseEffectBuffer @ 0x404f9c

/* ss_SS5Manager_releseEffectBuffer() */

void __thiscall ss_SS5Manager_releseEffectBuffer(SS5Manager *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  long lVar3;
  
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  if (0 < (long)puVar1 - (long)puVar2) {
    lVar3 = 0;
    do {
      lift_icall((void *)(*(long *)puVar2[lVar3] + 0x268), (long *)puVar2[lVar3],1);
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
      lVar3 = lVar3 + 1;
    } while (lVar3 < (long)puVar1 - (long)puVar2 >> 3);
  }
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  if (puVar2 != puVar1) {
    do {
      puVar1 = (undefined8 *)(puVar2 + 1);
      cocos2d_Ref_release((Ref *)*puVar2);
      puVar2 = (undefined8 *)(puVar1);
    } while (puVar1 != *(undefined8 **)(((unsigned char *)self) + 0x18));
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  }
  *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2;
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_releseEffectBuffer(0x304f9cUL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_releseEffectBuffer));
