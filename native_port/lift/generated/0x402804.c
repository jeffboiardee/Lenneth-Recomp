#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onTouchBegan @ 0x402804

/* fine_lib_Lib_MultiInput_onTouchBegan(cocos2d::Touch*, cocos2d::Event*) */

void fine_lib_Lib_MultiInput_onTouchBegan(Touch *param_1,Event *param_2)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  ulong uVar4;
  int *piVar5;
  int *piVar6;
  ulong uVar7;
  float fVar8;
  undefined8 local_48;
  int local_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  local_3c = *(int *)(((unsigned char *)param_2) + 0xc);
  uVar4 = (ulong)local_3c;
  if (local_3c < 5) {
    uVar7 = uVar4 >> 3 & 0x1ffffffffffffff8;
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar7) =
         *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x50) + uVar7) | 1L << (uVar4 & 0x3f);
    *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x20) + uVar4 * 4) = 1;
    cocos2d_Touch_getLocation();
                    /* try { // try from 00402880 to 00402883 has its CatchHandler @ 0040296c */
    puVar3 = (undefined8 *)lift_icall((void *)(**(long **)(((unsigned char *)param_1) + 8) + 0xa8), *(long **)(((unsigned char *)param_1) + 8));
    uVar2 = *puVar3;
                    /* try { // try from 00402898 to 0040289f has its CatchHandler @ 00402968 */
    fVar8 = (float)lift_icall((void *)(**(long **)(((unsigned char *)param_1) + 8) + 0x88), *(long **)(((unsigned char *)param_1) + 8));
    *(ulong *)(*(long *)(((unsigned char *)param_1) + 0x38) + (long)local_3c * 8) =
         CONCAT44((lift_f32hi((uint64_t)(local_48)) - lift_f32hi((uint64_t)(uVar2))) / fVar8,
                  (lift_f32lo((uint64_t)(local_48)) - lift_f32lo((uint64_t)(uVar2))) / fVar8);
    piVar5 = (int *)(*(int **)(((unsigned char *)param_1) + 0xb8));
    if ((ulong)((long)piVar5 - *(long *)(((unsigned char *)param_1) + 0xb0) >> 2) < 2) {
      if (*(int **)(((unsigned char *)param_1) + 0xc0) == piVar5) {
        lift_vector_push_back<int>((void *)(((unsigned char *)param_1) + 0xb0),&local_3c);
        piVar6 = (int *)(*(int **)(((unsigned char *)param_1) + 0xb8));
      }
      else {
        piVar6 = (int *)(piVar5 + 1);
        *piVar5 = local_3c;
        *(int **)(((unsigned char *)param_1) + 0xb8) = piVar6;
      }
      *(undefined8 *)
       (*(long *)(((unsigned char *)param_1) + 200) + ((long)piVar6 - *(long *)(((unsigned char *)param_1) + 0xb0)) * 2 + -8) =
           *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + (long)local_3c * 8);
      *(undefined8 *)
       (*(long *)(((unsigned char *)param_1) + 0xe0) + (*(long *)(((unsigned char *)param_1) + 0xb8) - *(long *)(((unsigned char *)param_1) + 0xb0)) * 2 + -8
       ) = *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x38) + (long)local_3c * 8);
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_onTouchBegan(0x302804UL, (void *)static_cast<void (*)(Touch *, Event *)>(&fine_lib_Lib_MultiInput_onTouchBegan));
