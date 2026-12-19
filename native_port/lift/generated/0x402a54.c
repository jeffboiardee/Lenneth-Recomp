#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onTouchEnded @ 0x402a54

/* fine_lib_Lib_MultiInput_onTouchEnded(cocos2d::Touch*, cocos2d::Event*) */

void fine_lib_Lib_MultiInput_onTouchEnded(Touch *param_1,Event *param_2)

{
  long lVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  undefined8 local_40;
  
  lVar3 = tpidr_el0;
  lVar4 = *(long *)(lVar3 + 0x28);
  iVar2 = *(int *)(((unsigned char *)param_2) + 0xc);
  uVar7 = (ulong)iVar2;
  if (iVar2 < 5) {
    uVar5 = uVar7 >> 3 & 0x1ffffffffffffff8;
    uVar6 = 1L << (uVar7 & 0x3f);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar5) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar5) & (uVar6 ^ 0xffffffffffffffff);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar5) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar5) & (uVar6 ^ 0xffffffffffffffff);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x80) + uVar5) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x80) + uVar5) & (uVar6 ^ 0xffffffffffffffff);
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x20) + uVar7 * 4) = 3;
    cocos2d_Touch_getLocation();
    *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + uVar7 * 8) = local_40;
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x98) + uVar7 * 4) = 0;
    lVar1 = *(long *)(((unsigned char *)param_1) + 0xb0);
    if (*(long *)(((unsigned char *)param_1) + 0xb8) - lVar1 != 0) {
      uVar7 = 0;
      do {
        if (*(int *)(lVar1 + uVar7 * 4) == iVar2) {
          *(long *)(((unsigned char *)param_1) + 0xb8) = lVar1;
          break;
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < (ulong)(*(long *)(((unsigned char *)param_1) + 0xb8) - lVar1 >> 2));
    }
  }
  if (*(long *)(lVar3 + 0x28) != lVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_onTouchEnded(0x302a54UL, (void *)static_cast<void (*)(Touch *, Event *)>(&fine_lib_Lib_MultiInput_onTouchEnded));
