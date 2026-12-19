#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// open @ 0x4bb46c

/* CommonDialogTextDisp_open(int) */

void CommonDialogTextDisp_open(int param_1)

{
  long lVar1;
  CommonDialogTextDisp *self;
  char *pcVar2;
  undefined8 in_x2;
  long lVar3;
  int iVar4;
  ulong uVar5;
  ulong uVar6;
  float *pfVar7;
  ulong uVar8;
  int iVar9;
  int iVar10;
  long lVar11;
  float fVar12;
  
  self = (CommonDialogTextDisp *)(ulong)(uint)param_1;
  if (((unsigned char *)self)[0x4c] == (unsigned char)0x0) {
    lVar3 = *(long *)(((unsigned char *)self) + 0x28);
    uVar5 = (*(long *)(((unsigned char *)self) + 0x30) - lVar3 >> 3) * 0x6db6db6db6db6db7;
    iVar4 = (int)uVar5;
    if (0 < iVar4) {
      uVar6 = uVar5 & 0xffffffff;
      fVar12 = 0.0;
      pfVar7 = (float *)(lVar3 + 0x24);
      uVar8 = uVar5;
      do {
        if (uVar8 == 0) goto LAB_004bb5e0;
        uVar6 = uVar6 - 1;
        uVar8 = uVar8 - 1;
        fVar12 = fVar12 + *pfVar7;
        pfVar7 = (float *)(pfVar7 + 0xe);
      } while (uVar6 != 0);
      if (0 < iVar4) {
        iVar9 = (int)((fVar12 / (float)iVar4) * 1.5);
        iVar4 = iVar9 * iVar4;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 1;
        }
        if (*(long *)(((unsigned char *)self) + 0x30) != lVar3) {
          iVar10 = 0;
          uVar6 = 0;
          lVar11 = 0x18;
          do {
            lVar1 = lVar3 + lVar11;
            if ((*(byte *)(lVar1 + -0x18) & 1) == 0) {
              pcVar2 = (char *)(lVar1 + -0x17);
            }
            else {
              pcVar2 = (char *)(*(char **)(lVar1 + -8));
            }
            pfVar7 = (float *)(lVar3 + lVar11);
            CommonDialogTextDisp_addLineFunc(self,pcVar2,*pfVar7,(pfVar7[1] - (float)(iVar4 >> 1)) + (float)iVar10,
                        (uint)in_x2,pfVar7[3],(uint)pfVar7[4],(int)(intptr_t)pfVar7[5],(int)(intptr_t)pfVar7[6]);
            if ((uVar5 & 0xffffffff) - 1 == uVar6) goto LAB_004bb494;
            lVar3 = *(long *)(((unsigned char *)self) + 0x28);
            uVar6 = uVar6 + 1;
            lVar11 = lVar11 + 0x38;
            iVar10 = iVar10 + iVar9;
          } while (uVar6 < (ulong)((*(long *)(((unsigned char *)self) + 0x30) - lVar3 >> 3) * 0x6db6db6db6db6db7));
        }
LAB_004bb5e0:
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
    }
  }
LAB_004bb494:
                    /* WARNING: Could not recover jumptable at 0x004bb4bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x40), self,1);
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_open(0x3bb46cUL, (void *)static_cast<void (*)(int)>(&CommonDialogTextDisp_open));
