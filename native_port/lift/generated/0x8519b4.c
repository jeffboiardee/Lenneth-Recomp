#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleUpdate @ 0x8519b4

/* cocos2d_Scheduler_unscheduleUpdate(void*) */

void __thiscall cocos2d_Scheduler_unscheduleUpdate(Scheduler *self,void *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  long *plVar5;
  long lVar6;
  
  if ((param_1 != (void *)0x0) && (*(long *)(((unsigned char *)self) + 0x28) != 0)) {
    uVar4 = (uint)(ulong)param_1;
    iVar1 = (int)((ulong)param_1 >> 0x20) + -0x61c88647;
    uVar4 = ((uVar4 & 0xff000000) - iVar1) + (uVar4 & 0xff0000) + (uVar4 & 0xff00) + (uVar4 & 0xff)
            + 0x9f49bac2 ^ 0x7f76d;
    uVar2 = (iVar1 - uVar4) + 0x1124109 ^ uVar4 << 8;
    uVar3 = 0xfeedbef7 - (uVar4 + uVar2) ^ uVar2 >> 0xd;
    uVar4 = (uVar4 - uVar2) - uVar3 ^ uVar3 >> 0xc;
    plVar5 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50));
    uVar2 = (uVar2 - uVar3) - uVar4 ^ uVar4 << 0x10;
    uVar3 = (uVar3 - uVar4) - uVar2 ^ uVar2 >> 5;
    uVar4 = (uVar4 - uVar2) - uVar3 ^ uVar3 >> 3;
    uVar2 = (uVar2 - uVar3) - uVar4 ^ uVar4 << 10;
    for (lVar6 = *(long *)(*plVar5 +
                          (ulong)(((uVar3 - uVar4) - uVar2 ^ uVar2 >> 0xf) & (int)(intptr_t)plVar5[1] - 1U) *
                          0x10); lVar6 != 0; lVar6 = *(long *)(lVar6 + 0x70)) {
      lVar6 = lVar6 - plVar5[4];
      if ((*(int *)(lVar6 + 0x80) == 8) && ((void *)**(undefined8 **)(lVar6 + 0x78) == param_1)) {
        if (((byte *)self)[0x41] == (byte)0x0) {
          cocos2d_Scheduler_removeUpdateFromHash(self,*(_listEntry **)(lVar6 + 8));
          return;
        }
        ((byte *)(*(_listEntry **)(lVar6 + 8)))[0x4d] = (byte)0x1;
        return;
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_unscheduleUpdate(0x7519b4UL, (void *)static_cast<void (*)(Scheduler *, void *)>(&cocos2d_Scheduler_unscheduleUpdate));
