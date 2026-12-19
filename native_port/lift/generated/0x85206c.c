#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAllWithMinPriority @ 0x85206c

/* cocos2d_Scheduler_unscheduleAllWithMinPriority(int) */

void __thiscall cocos2d_Scheduler_unscheduleAllWithMinPriority(Scheduler *self,int param_1)

{
  undefined8 *puVar1;
  long lVar2;
  long lVar3;
  
  lVar2 = *(long *)(((unsigned char *)self) + 0x30);
  while (lVar2 != 0) {
    puVar1 = (undefined8 *)(lVar2 + 8);
    lVar2 = *(long *)(lVar2 + 0x38);
    cocos2d_Scheduler_unscheduleAllForTarget(self,(void *)*puVar1);
  }
  if (param_1 < 0) {
    lVar2 = *(long *)(((unsigned char *)self) + 0x10);
    if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
      do {
        lVar3 = *(long *)(lVar2 + 8);
        if (param_1 <= *(int *)(lVar2 + 0x48)) {
          cocos2d_Scheduler_unscheduleUpdate(self,*(void **)(lVar2 + 0x40));
        }
        lVar2 = lVar3;
      } while (lVar3 != 0);
      goto LAB_008520dc;
    }
  }
  else {
LAB_008520dc:
    if (0 < param_1) goto LAB_00852104;
  }
  lVar2 = *(long *)(((unsigned char *)self) + 0x18);
  while (lVar2 != 0) {
    puVar1 = (undefined8 *)(lVar2 + 0x40);
    lVar2 = *(long *)(lVar2 + 8);
    cocos2d_Scheduler_unscheduleUpdate(self,(void *)*puVar1);
  }
LAB_00852104:
  lVar2 = *(long *)(((unsigned char *)self) + 0x20);
  while (lVar3 = lVar2, lVar3 != 0) {
    lVar2 = *(long *)(lVar3 + 8);
    if (param_1 <= *(int *)(lVar3 + 0x48)) {
      cocos2d_Scheduler_unscheduleUpdate(self,*(void **)(lVar3 + 0x40));
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_unscheduleAllWithMinPriority(0x75206cUL, (void *)static_cast<void (*)(Scheduler *, int)>(&cocos2d_Scheduler_unscheduleAllWithMinPriority));
