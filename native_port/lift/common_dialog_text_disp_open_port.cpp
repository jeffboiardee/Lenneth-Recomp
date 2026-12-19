#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of CommonDialogTextDisp::open(int) (vaddr 0x3bb46c). Ghidra dropped the `this` receiver and
// rebuilt `self` from the first parameter with a 32-bit cast (`self = (CommonDialogTextDisp *)(ulong)(uint)
// param_1;`), truncating the heap pointer and crashing the virtual dispatch. This port keeps the original
// line-layout logic but takes the receiver as a real 64-bit pointer. The original reads x2 for the text
// colour argument to addLineFunc; the recompiled caller never sets x2, so 0 is passed (text colour default).

extern long FUN_003ea158(...);

namespace {

void common_dialog_text_disp_open(CommonDialogTextDisp *self, int /*mode*/) {
  long lVar1;
  char *pcVar2;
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
        if (uVar8 == 0) goto LAB_throw;
        uVar6 = uVar6 - 1;
        uVar8 = uVar8 - 1;
        fVar12 = fVar12 + *pfVar7;
        pfVar7 = (float *)(pfVar7 + 0xe);
      } while (uVar6 != 0);
      if (0 < iVar4) {
        iVar9 = (int)((fVar12 / (float)iVar4) * 1.5f);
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
            } else {
              pcVar2 = (char *)(*(char **)(lVar1 + -8));
            }
            pfVar7 = (float *)(lVar3 + lVar11);
            CommonDialogTextDisp_addLineFunc(self, pcVar2, *pfVar7,
                        (pfVar7[1] - (float)(iVar4 >> 1)) + (float)iVar10,
                        (uint)0, pfVar7[3], (uint)pfVar7[4],
                        (int)(intptr_t)pfVar7[5], (int)(intptr_t)pfVar7[6]);
            if ((uVar5 & 0xffffffff) - 1 == uVar6) goto LAB_done;
            lVar3 = *(long *)(((unsigned char *)self) + 0x28);
            uVar6 = uVar6 + 1;
            lVar11 = lVar11 + 0x38;
            iVar10 = iVar10 + iVar9;
          } while (uVar6 < (ulong)((*(long *)(((unsigned char *)self) + 0x30) - lVar3 >> 3) * 0x6db6db6db6db6db7));
        }
LAB_throw:
        FUN_003ea158("vector");
      }
    }
  }
LAB_done:
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x40), self, 1);
}

}  // namespace

static lift_fn_register lift_reg_common_dialog_text_disp_open(
    0x3bb46cUL, (void *)static_cast<void (*)(CommonDialogTextDisp *, int)>(&common_dialog_text_disp_open));
