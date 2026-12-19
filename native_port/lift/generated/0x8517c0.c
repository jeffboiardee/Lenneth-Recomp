#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedulePerFrame @ 0x8517c0

/* cocos2d_Scheduler_schedulePerFrame(std::function<void (float)> const&, void*, int,
   bool) */

void __thiscall
cocos2d_Scheduler_schedulePerFrame__0x8517c0(Scheduler *self,function *param_1,void *param_2,int param_3,bool param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  Scheduler *pSVar4;
  long *plVar5;
  long lVar6;
  undefined8 *puVar7;
  long lVar8;
  uint uVar9;
  
  if (*(long *)(((unsigned char *)self) + 0x28) != 0) {
    uVar9 = (uint)(ulong)param_2;
    iVar1 = (int)((ulong)param_2 >> 0x20) + -0x61c88647;
    uVar9 = ((uVar9 & 0xff000000) - iVar1) + (uVar9 & 0xff0000) + (uVar9 & 0xff00) + (uVar9 & 0xff)
            + 0x9f49bac2 ^ 0x7f76d;
    plVar5 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50));
    uVar2 = (iVar1 - uVar9) + 0x1124109 ^ uVar9 << 8;
    uVar3 = 0xfeedbef7 - (uVar9 + uVar2) ^ uVar2 >> 0xd;
    uVar9 = (uVar9 - uVar2) - uVar3 ^ uVar3 >> 0xc;
    uVar2 = (uVar2 - uVar3) - uVar9 ^ uVar9 << 0x10;
    uVar3 = (uVar3 - uVar9) - uVar2 ^ uVar2 >> 5;
    uVar9 = (uVar9 - uVar2) - uVar3 ^ uVar3 >> 3;
    uVar2 = (uVar2 - uVar3) - uVar9 ^ uVar9 << 10;
    lVar6 = *(long *)(*plVar5 +
                     (ulong)(((uVar3 - uVar9) - uVar2 ^ uVar2 >> 0xf) & (int)(intptr_t)plVar5[1] - 1U) * 0x10)
    ;
    if (lVar6 != 0) {
      lVar8 = plVar5[4];
      while ((puVar7 = (undefined8 *)(lVar6 - lVar8), *(int *)(puVar7 + 0x10) != 8 ||
             (*(void **)puVar7[0xf] != param_2))) {
        lVar6 = puVar7[0xe];
        if (lVar6 == 0) goto LAB_00851950;
        lVar8 = plVar5[4];
      }
      if ((*(int *)(*(long *)*puVar7 + 0x48) == param_3) || (((byte *)self)[0x41] != (byte)0x0)) {
        *(undefined1 *)(puVar7[1] + 0x4d) = 0;
        *(bool *)(puVar7[1] + 0x4c) = param_4;
        return;
      }
      cocos2d_Scheduler_unscheduleUpdate(self,param_2);
    }
  }
LAB_00851950:
  if (param_3 == 0) {
    cocos2d_Scheduler_appendIn(self,(_listEntry **)(((unsigned char *)self) + 0x18),param_1,param_2,param_4);
    return;
  }
  if (param_3 < 0) {
    pSVar4 = (Scheduler *)(((unsigned char *)self) + 0x10);
  }
  else {
    pSVar4 = (Scheduler *)(((unsigned char *)self) + 0x20);
  }
  cocos2d_Scheduler_priorityIn(self,(_listEntry **)pSVar4,param_1,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_schedulePerFrame(0x7517c0UL, (void *)static_cast<void (*)(Scheduler *, function *, void *, int, bool)>(&cocos2d_Scheduler_schedulePerFrame__0x8517c0));
