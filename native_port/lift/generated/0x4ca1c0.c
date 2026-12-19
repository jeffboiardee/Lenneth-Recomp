#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addScrollSsaeDataNow @ 0x4ca1c0

/* CommonDialog_addScrollSsaeDataNow(CSprSSBP::StInfoSSAE*) */

void __thiscall CommonDialog_addScrollSsaeDataNow(CommonDialog *self,StInfoSSAE *param_1)

{
  long lVar1;
  long *plVar2;
  Node *pNVar3;
  undefined8 *puVar4;
  long lVar5;
  FLabel *this_00;
  long lVar6;
  StInfoSSAE *local_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  uStack_50 = 0xffffffff;
  puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x290));
  local_58 = (StInfoSSAE *)(param_1);
  if (puVar4 == *(undefined8 **)(((unsigned char *)self) + 0x298)) {
    lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                *)(((unsigned char *)self) + 0x288),(CommonDialog_ADD_SSAE_DATA *)&local_58);
    lVar5 = *(long *)(((unsigned char *)local_58) + 0x30);
  }
  else {
    puVar4[1] = (undefined8)(CONCAT44(uStack_4c,0xffffffff));
    *puVar4 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x290) = puVar4 + 2;
    lVar5 = *(long *)(((unsigned char *)param_1) + 0x30);
  }
  if (lVar5 != 0) {
    cocos2d_Ref_retain(*(Ref **)(lVar5 + 0x48));
    plVar2 = (long *)lift_icall((void *)(**(long **)(*(long *)(((unsigned char *)local_58) + 0x30) + 0x48) + 0x250), *(long **)(*(long *)(((unsigned char *)local_58) + 0x30) + 0x48));
    lift_icall((void *)(*plVar2 + 0x270), plVar2,*(undefined8 *)(*(long *)(((unsigned char *)local_58) + 0x30) + 0x48),1);
    plVar2 = (long *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
    lift_icall((void *)(*plVar2 + 0x1f8), plVar2,*(undefined8 *)(*(long *)(((unsigned char *)local_58) + 0x30) + 0x48));
  }
  if (0 < *(int *)(((unsigned char *)local_58) + 0x30d0)) {
    lVar5 = 0;
    lVar6 = 0x8d8;
    do {
      this_00 = (FLabel *)(*(FLabel **)(((unsigned char *)local_58) + lVar6));
      pNVar3 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
      FLabel_setNode(this_00,pNVar3);
      lVar5 = lVar5 + 1;
      lVar6 = lVar6 + 0x50;
    } while (lVar5 < *(int *)(((unsigned char *)local_58) + 0x30d0));
  }
  ScrollModule_addButton(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18),local_58);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_addScrollSsaeDataNow(0x3ca1c0UL, (void *)static_cast<void (*)(CommonDialog *, StInfoSSAE *)>(&CommonDialog_addScrollSsaeDataNow));
