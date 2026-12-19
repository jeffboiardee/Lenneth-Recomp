#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createEffectBuffer @ 0x405048

/* ss_SS5Manager_createEffectBuffer(int) */

void __thiscall ss_SS5Manager_createEffectBuffer(SS5Manager *self,int param_1)

{
  long *plVar1;
  long lVar2;
  Ref *pRVar3;
  undefined8 *puVar4;
  void *this_00;
  undefined8 *puVar5;
  long lVar6;
  Ref *local_50;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  this_00 = (void *)(((unsigned char *)self) + 0x10);
  puVar5 = (undefined8 *)(*(undefined8 **)this_00);
  puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  if (0 < (long)puVar4 - (long)puVar5) {
    lVar6 = 0;
    do {
      lift_icall((void *)(*(long *)puVar5[lVar6] + 0x268), (long *)puVar5[lVar6],1);
      puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
      puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
      lVar6 = lVar6 + 1;
    } while (lVar6 < (long)puVar4 - (long)puVar5 >> 3);
  }
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  if (puVar5 != puVar4) {
    do {
      puVar4 = (undefined8 *)(puVar5 + 1);
      cocos2d_Ref_release((Ref *)*puVar5);
      puVar5 = (undefined8 *)(puVar4);
    } while (puVar4 != *(undefined8 **)(((unsigned char *)self) + 0x18));
    puVar5 = (undefined8 *)(*(undefined8 **)this_00);
  }
  *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar5;
  if (0 < param_1) {
    do {
      pRVar3 = (Ref *)CustomSprite_create();
      *(long *)(((unsigned char *)pRVar3) + 0x5d8) = 0;
      lift_icall((void *)(*(long *)((unsigned char *)pRVar3) + 0x160), pRVar3,0);
      plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
      local_50 = (Ref *)(pRVar3);
      if (plVar1 == *(long **)(((unsigned char *)self) + 0x20)) {
        lift_vector_push_back<CustomSprite*>(this_00,(CustomSprite **)&local_50);
      }
      else {
        *plVar1 = (long)pRVar3;
        *(long **)(((unsigned char *)self) + 0x18) = plVar1 + 1;
      }
      cocos2d_Ref_retain(local_50);
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_createEffectBuffer(0x305048UL, (void *)static_cast<void (*)(SS5Manager *, int)>(&ss_SS5Manager_createEffectBuffer));
