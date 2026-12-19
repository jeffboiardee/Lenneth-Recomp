#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAllForTarget @ 0x852148

/* cocos2d_Scheduler_unscheduleAllForTarget(void*) */

void __thiscall cocos2d_Scheduler_unscheduleAllForTarget__0x852148(Scheduler *self,void *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  ulong uVar4;
  long *plVar5;
  long lVar6;
  uint uVar7;
  _hashSelectorEntry *p_Var8;
  
  if (param_1 == (void *)0x0) {
    return;
  }
  if (*(long *)(((unsigned char *)self) + 0x30) != 0) {
    uVar7 = (uint)(ulong)param_1;
    iVar1 = (int)((ulong)param_1 >> 0x20) + -0x61c88647;
    uVar7 = ((uVar7 & 0xff000000) - iVar1) + (uVar7 & 0xff0000) + (uVar7 & 0xff00) + (uVar7 & 0xff)
            + 0x9f49bac2 ^ 0x7f76d;
    uVar2 = (iVar1 - uVar7) + 0x1124109 ^ uVar7 << 8;
    uVar3 = 0xfeedbef7 - (uVar7 + uVar2) ^ uVar2 >> 0xd;
    uVar7 = (uVar7 - uVar2) - uVar3 ^ uVar3 >> 0xc;
    plVar5 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x30) + 0x28));
    uVar2 = (uVar2 - uVar3) - uVar7 ^ uVar7 << 0x10;
    uVar3 = (uVar3 - uVar7) - uVar2 ^ uVar2 >> 5;
    uVar7 = (uVar7 - uVar2) - uVar3 ^ uVar3 >> 3;
    uVar2 = (uVar2 - uVar3) - uVar7 ^ uVar7 << 10;
    lVar6 = *(long *)(*plVar5 +
                     (ulong)(((uVar3 - uVar7) - uVar2 ^ uVar2 >> 0xf) & (int)(intptr_t)plVar5[1] - 1U) * 0x10)
    ;
    while (lVar6 != 0) {
      p_Var8 = (_hashSelectorEntry *)(lVar6 - plVar5[4]);
      if ((*(int *)(((unsigned char *)p_Var8) + 0x58) == 8) && ((void *)**(undefined8 **)(((unsigned char *)p_Var8) + 0x50) == param_1)) {
        uVar4 = (decltype(uVar4))cocos2d_ccArrayContainsObject(*(_ccArray **)p_Var8,*(Ref **)(((unsigned char *)p_Var8) + 0x18));
        if (((uVar4 & 1) != 0) && (((unsigned char *)p_Var8)[0x20] == (unsigned char)0x0)) {
          cocos2d_Ref_retain(*(Ref **)(((unsigned char *)p_Var8) + 0x18));
          ((unsigned char *)p_Var8)[0x20] = (unsigned char)0x1;
        }
        cocos2d_ccArrayRemoveAllObjects(*(_ccArray **)p_Var8);
        if (*(_hashSelectorEntry **)(((unsigned char *)self) + 0x38) == p_Var8) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x40) = 0x1;
        }
        else {
          cocos2d_Scheduler_removeHashElement(self,p_Var8);
        }
        break;
      }
      lVar6 = *(long *)(((unsigned char *)p_Var8) + 0x48);
    }
  }
  cocos2d_Scheduler_unscheduleUpdate(self,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_unscheduleAllForTarget(0x752148UL, (void *)static_cast<void (*)(Scheduler *, void *)>(&cocos2d_Scheduler_unscheduleAllForTarget__0x852148));
