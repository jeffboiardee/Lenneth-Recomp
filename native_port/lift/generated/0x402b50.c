#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onTouchCancelled @ 0x402b50

/* fine_lib_Lib_MultiInput_onTouchCancelled(cocos2d::Touch*, cocos2d::Event*) */

void fine_lib_Lib_MultiInput_onTouchCancelled(Touch *param_1,Event *param_2)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  undefined8 local_40;
  
  lVar1 = tpidr_el0;
  lVar2 = *(long *)(lVar1 + 0x28);
  uVar5 = (ulong)*(int *)(((unsigned char *)param_2) + 0xc);
  if (*(int *)(((unsigned char *)param_2) + 0xc) < 5) {
    uVar3 = uVar5 >> 3 & 0x1ffffffffffffff8;
    uVar4 = 1L << (uVar5 & 0x3f);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar3) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar3) & (uVar4 ^ 0xffffffffffffffff);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar3) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x68) + uVar3) & (uVar4 ^ 0xffffffffffffffff);
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x80) + uVar3) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x80) + uVar3) & (uVar4 ^ 0xffffffffffffffff);
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x20) + uVar5 * 4) = 3;
    cocos2d_Touch_getLocation();
    *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + uVar5 * 8) = local_40;
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x98) + uVar5 * 4) = 0;
    *(undefined8 *)(((unsigned char *)param_1) + 0xb8) = *(undefined8 *)(((unsigned char *)param_1) + 0xb0);
  }
  if (*(long *)(lVar1 + 0x28) != lVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_onTouchCancelled(0x302b50UL, (void *)static_cast<void (*)(Touch *, Event *)>(&fine_lib_Lib_MultiInput_onTouchCancelled));
