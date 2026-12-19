#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateEmitter @ 0x411ec0

/* ss_SsEffectEmitter_updateEmitter(double, int) */

void __thiscall ss_SsEffectEmitter_updateEmitter(SsEffectEmitter *self,double param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  int iVar7;
  long lVar8;
  int *piVar9;
  long lVar10;
  int *piVar11;
  int iVar12;
  
  lVar8 = *(long *)(((unsigned char *)self) + 0x1a8);
  uVar5 = *(long *)(((unsigned char *)self) + 0x1b0) - lVar8;
  if (0 < (int)(uVar5 >> 2)) {
    lVar10 = *(long *)(((unsigned char *)self) + 400);
    lVar4 = 0;
    iVar2 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x198) - lVar10) >> 2) * -0x55555555;
    lVar6 = 0xc;
    while( true ) {
      iVar12 = *(int *)(lVar8 + lVar4 * 4);
      *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + -4) = 0;
      iVar1 = param_2 * 0x1d95 + (int)lVar4;
      iVar3 = 0;
      if (iVar2 != 0) {
        iVar3 = iVar1 / iVar2;
      }
      iVar1 = iVar1 - iVar3 * iVar2;
      *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6) = 0;
      piVar11 = (int *)(lVar10 + (long)iVar1 * 0xc + 8);
      iVar3 = *piVar11;
      if (iVar3 != 0) {
        iVar7 = (int)(param_1 - (double)(long)iVar12);
        iVar12 = 0;
        if (iVar3 != 0) {
          iVar12 = iVar7 / iVar3;
        }
        *(int *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + -8) = iVar12;
        *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 4) =
             (long)*(int *)(*(long *)(((unsigned char *)self) + 0x1a8) + lVar4 * 4) + (long)(iVar12 * iVar3);
        piVar9 = (int *)(lVar10 + (long)iVar1 * 0xc + 4);
        *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 0xc) =
             *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 4) + (long)*piVar9;
        lVar8 = *(long *)(((unsigned char *)self) + 0x1c0) + lVar6;
        if (((double)*(long *)(lVar8 + 4) <= param_1) && (param_1 < (double)*(long *)(lVar8 + 0xc)))
        {
          *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + -4) = 1;
          *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6) = 1;
        }
        if (((unsigned char *)self)[0x84] == (unsigned char)0x0) {
          lVar8 = *(long *)(((unsigned char *)self) + 0x1c0) + lVar6;
          if (*(long *)(lVar8 + 4) < (long)*(int *)(((unsigned char *)self) + 0x6c)) {
            *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6) = 1;
          }
          else {
            *(undefined4 *)(lVar8 + -4) = 0;
            iVar1 = *piVar11;
            iVar12 = *(int *)(((unsigned char *)self) + 0x6c) - *(int *)(*(long *)(((unsigned char *)self) + 0x1a8) + lVar4 * 4);
            iVar3 = 0;
            if (iVar1 != 0) {
              iVar3 = iVar12 / iVar1;
            }
            *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 4) =
                 (long)(*(int *)(((unsigned char *)self) + 0x6c) + (iVar3 * iVar1 - iVar12));
            *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 0xc) =
                 *(long *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + 4) + (long)*piVar9;
            *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6) = 0;
          }
        }
        if (iVar7 < 0) {
          *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6 + -4) = 0;
          *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x1c0) + lVar6) = 0;
        }
      }
      if ((uVar5 >> 2 & 0xffffffff) - 1 == lVar4) break;
      lVar10 = *(long *)(((unsigned char *)self) + 400);
      lVar8 = *(long *)(((unsigned char *)self) + 0x1a8);
      lVar4 = lVar4 + 1;
      lVar6 = lVar6 + 0x20;
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_updateEmitter(0x311ec0UL, (void *)static_cast<void (*)(SsEffectEmitter *, double, int)>(&ss_SsEffectEmitter_updateEmitter));
