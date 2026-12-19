#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isHit @ 0x3e7dcc

/* CSprSSBP_StInfoSSAE_isHit(int*, int*, int*) */

unsigned long __thiscall CSprSSBP_StInfoSSAE_isHit(StInfoSSAE *self,int *param_1,int *param_2,int *param_3)

{
  long lVar1;
  undefined8 uVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int local_60;
  int iStack_5c;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[5] != (unsigned char)0x0) {
    iVar3 = 0;
    do {
      CCursor_GetMultiTouchPosition(iVar3,&iStack_5c,&local_60);
      if ((iVar3 != 0) && (((unsigned char *)self)[0x30fc] != (unsigned char)0x0)) {
        uVar2 = 0;
        *param_2 = 0;
        *param_3 = 0;
        goto LAB_003e7ef0;
      }
      *param_2 = iStack_5c;
      *param_3 = local_60;
      *param_1 = iVar3;
      fVar5 = *(float *)(((unsigned char *)self) + 0x48);
      fVar6 = (float)iStack_5c;
      fVar4 = (float)local_60;
      if (*(float *)(((unsigned char *)self) + 8) == 0.0) {
        if ((((fVar5 + *(float *)(((unsigned char *)self) + 0x70) <= fVar6) &&
             (fVar6 <= fVar5 + *(float *)(((unsigned char *)self) + 0x7c))) &&
            (*(float *)(((unsigned char *)self) + 0x4c) + *(float *)(((unsigned char *)self) + 0x74) <= fVar4)) &&
           (fVar4 <= *(float *)(((unsigned char *)self) + 0x4c) + *(float *)(((unsigned char *)self) + 0x80))) {
LAB_003e7ed4:
          uVar2 = 1;
          goto LAB_003e7ef0;
        }
      }
      else if (SQRT((fVar5 - fVar6) * (fVar5 - fVar6) +
                    (*(float *)(((unsigned char *)self) + 0x4c) - fVar4) * (*(float *)(((unsigned char *)self) + 0x4c) - fVar4)) <=
               *(float *)(((unsigned char *)self) + 8)) goto LAB_003e7ed4;
      iVar3 = iVar3 + 1;
    } while (iVar3 != 5);
  }
  uVar2 = 0;
LAB_003e7ef0:
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_isHit(0x2e7dccUL, (void *)static_cast<unsigned long (*)(StInfoSSAE *, int *, int *, int *)>(&CSprSSBP_StInfoSSAE_isHit));
