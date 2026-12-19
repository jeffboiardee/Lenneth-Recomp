#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onTouchMoved @ 0x402970

/* fine_lib_Lib_MultiInput_onTouchMoved(cocos2d::Touch*, cocos2d::Event*) */

void fine_lib_Lib_MultiInput_onTouchMoved(Touch *param_1,Event *param_2)

{
  int iVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  undefined8 local_40;
  
  lVar2 = tpidr_el0;
  lVar3 = *(long *)(lVar2 + 0x28);
  iVar1 = *(int *)(((unsigned char *)param_2) + 0xc);
  uVar7 = (ulong)iVar1;
  if (iVar1 < 5) {
    uVar5 = uVar7 >> 3 & 0x1ffffffffffffff8;
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar5) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar5) | 1L << (uVar7 & 0x3f);
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x20) + uVar7 * 4) = 2;
    cocos2d_Touch_getLocation();
    *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + uVar7 * 8) = local_40;
    lVar4 = *(long *)(((unsigned char *)param_1) + 0xb0);
    lVar6 = *(long *)(((unsigned char *)param_1) + 0xb8);
    if (lVar6 != lVar4) {
      uVar5 = 0;
      do {
        if (*(int *)(lVar4 + uVar5 * 4) == iVar1) {
          *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0xe0) + uVar5 * 8) =
               *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + uVar7 * 8);
          lVar4 = *(long *)(((unsigned char *)param_1) + 0xb0);
          lVar6 = *(long *)(((unsigned char *)param_1) + 0xb8);
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < (ulong)(lVar6 - lVar4 >> 2));
    }
  }
  if (*(long *)(lVar2 + 0x28) != lVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_onTouchMoved(0x302970UL, (void *)static_cast<void (*)(Touch *, Event *)>(&fine_lib_Lib_MultiInput_onTouchMoved));
