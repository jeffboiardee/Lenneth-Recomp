#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" void FUN_0040ea94(void);
// dispatchEventToListeners @ 0x842b94

/* cocos2d_EventDispatcher_dispatchEventToListeners(cocos2d::EventDispatcher::EventListenerVector*,
   std::function<bool (cocos2d::EventListener*)> const&) */

unsigned long __thiscall
cocos2d_EventDispatcher_dispatchEventToListeners(EventDispatcher *self,EventListenerVector *param_1,function *param_2)

{
  long *plVar1;
  long lVar2;
  long *plVar3;
  long *plVar4;
  long *plVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  long local_50;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  plVar1 = (long *)(*(long **)param_1);
  plVar4 = (long *)(*(long **)(((unsigned char *)param_1) + 8));
  if (plVar1 != (long *)0x0) {
    lVar7 = *plVar1;
    if ((lVar7 != plVar1[1]) && (lVar6 = *(long *)(((unsigned char *)param_1) + 0x10), 0 < lVar6)) {
      if (plVar1[1] != lVar7) {
        uVar9 = 0;
        do {
          lVar7 = *(long *)(lVar7 + uVar9 * 8);
          if (((*(char *)(lVar7 + 0x71) != '\0') && (*(char *)(lVar7 + 0x70) == '\0')) &&
             (*(char *)(lVar7 + 0x60) != '\0')) {
            plVar3 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
            local_50 = lVar7;
            if (plVar3 == (long *)0x0) goto LAB_00842d54;
            self = (EventDispatcher *)lift_icall((void *)(*plVar3 + 0x30), plVar3,&local_50);
            if (((ulong)self & 1) != 0) goto LAB_00842d2c;
            lVar6 = *(long *)(((unsigned char *)param_1) + 0x10);
          }
          uVar9 = uVar9 + 1;
          if (lVar6 <= (long)uVar9) goto LAB_00842c50;
          lVar7 = *plVar1;
        } while (uVar9 < (ulong)(plVar1[1] - lVar7 >> 3));
      }
      goto LAB_00842cdc;
    }
  }
  uVar9 = 0;
LAB_00842c50:
  if (plVar4 != (long *)0x0) {
    plVar3 = (long *)plVar4[1];
    lVar7 = local_50;
    for (plVar4 = (long *)*plVar4; local_50 = lVar7, plVar4 != plVar3; plVar4 = plVar4 + 1) {
      local_50 = *plVar4;
      if (((*(char *)(local_50 + 0x71) != '\0') && (*(char *)(local_50 + 0x70) == '\0')) &&
         (*(char *)(local_50 + 0x60) != '\0')) {
        plVar5 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
        if (plVar5 == (long *)0x0) goto LAB_00842d54;
        self = (EventDispatcher *)lift_icall((void *)(*plVar5 + 0x30), plVar5,&local_50);
        lVar7 = local_50;
        if (((ulong)self & 1) != 0) goto LAB_00842d2c;
      }
      local_50 = lVar7;
      lVar7 = local_50;
    }
  }
  if (plVar1 != (long *)0x0) {
    lVar7 = *plVar1;
    uVar8 = plVar1[1] - lVar7 >> 3;
    if ((long)uVar9 < (long)uVar8) {
      if (uVar9 < uVar8) {
        do {
          lVar7 = *(long *)(lVar7 + uVar9 * 8);
          if (((*(char *)(lVar7 + 0x71) != '\0') && (*(char *)(lVar7 + 0x70) == '\0')) &&
             (*(char *)(lVar7 + 0x60) != '\0')) {
            plVar4 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
            local_50 = lVar7;
            if (plVar4 == (long *)0x0) {
LAB_00842d54:
                    /* WARNING: Subroutine does not return */
              FUN_0040ea94();
            }
            self = (EventDispatcher *)lift_icall((void *)(*plVar4 + 0x30), plVar4,&local_50);
            if (((ulong)self & 1) != 0) goto LAB_00842d2c;
          }
          if (uVar8 - 1 == uVar9) goto LAB_00842d2c;
          lVar7 = *plVar1;
          uVar9 = uVar9 + 1;
        } while (uVar9 < (ulong)(plVar1[1] - lVar7 >> 3));
      }
LAB_00842cdc:
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("vector");
    }
  }
LAB_00842d2c:
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_dispatchEventToListeners(0x742b94UL, (void *)static_cast<unsigned long (*)(EventDispatcher *, EventListenerVector *, function *)>(&cocos2d_EventDispatcher_dispatchEventToListeners));
