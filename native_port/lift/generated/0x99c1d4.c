#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" ulong FUN_0099bfd8(long param_1,long *param_2) LIFT_C_LABEL("FUN_0099bfd8");
// FUN_0099c1d4 @ 0x99c1d4

void FUN_0099c1d4(long param_1) LIFT_C_LABEL("FUN_0099c1d4");
void FUN_0099c1d4(long param_1)

{
  int *piVar1;
  long lVar2;
  int iVar3;
  bool bVar4;
  short *psVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  int iVar9;
  long lVar10;
  
  lVar10 = *(long *)(param_1 + 0x250);
  if (*(long *)(lVar10 + 0x20) != 0) {
    if (((*(int *)(param_1 + 0x68) != 0) && (*(int *)(param_1 + 0x13c) != 0)) &&
       (*(long *)(param_1 + 0xc0) != 0)) {
      lVar6 = *(long *)(lVar10 + 0xd8);
      if (lVar6 == 0) {
        lVar6 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,(long)*(int *)(param_1 + 0x38) * 0x18);
        *(long *)(lVar10 + 0xd8) = lVar6;
      }
      if ((((0 < *(int *)(param_1 + 0x38)) &&
           (psVar5 = *(short **)(*(long *)(param_1 + 0x130) + 0x50), psVar5 != (short *)0x0)) &&
          ((*psVar5 != 0 && ((psVar5[1] != 0 && (psVar5[8] != 0)))))) && (psVar5[0x10] != 0)) {
        lVar7 = 0;
        bVar4 = false;
        iVar9 = 0;
        lVar8 = *(long *)(param_1 + 0x130);
        while( true ) {
          iVar9 = iVar9 + 1;
          if ((psVar5[9] == 0) || (psVar5[2] == 0)) goto LAB_0099c1f8;
          lVar2 = *(long *)(param_1 + 0xc0) + lVar7;
          piVar1 = (int *)(*(long *)(param_1 + 0xc0) + lVar7);
          lVar7 = lVar7 + 0x100;
          if (*piVar1 < 0) goto LAB_0099c1f8;
          *(undefined4 *)(lVar6 + 4) = *(undefined4 *)(lVar2 + 4);
          iVar3 = *(int *)(lVar2 + 4);
          *(undefined4 *)(lVar6 + 8) = *(undefined4 *)(lVar2 + 8);
          if (iVar3 != 0) {
            bVar4 = true;
          }
          iVar3 = *(int *)(lVar2 + 8);
          *(undefined4 *)(lVar6 + 0xc) = *(undefined4 *)(lVar2 + 0xc);
          if (iVar3 != 0) {
            bVar4 = true;
          }
          iVar3 = *(int *)(lVar2 + 0xc);
          *(undefined4 *)(lVar6 + 0x10) = *(undefined4 *)(lVar2 + 0x10);
          if (iVar3 != 0) {
            bVar4 = true;
          }
          iVar3 = *(int *)(lVar2 + 0x10);
          *(undefined4 *)(lVar6 + 0x14) = *(undefined4 *)(lVar2 + 0x14);
          if (iVar3 != 0) {
            bVar4 = true;
          }
          if (*(int *)(lVar2 + 0x14) != 0) {
            bVar4 = true;
          }
          if (*(int *)(param_1 + 0x38) <= iVar9) break;
          psVar5 = (short *)(*(short **)(lVar8 + 0xb0));
          if ((((psVar5 == (short *)0x0) || (*psVar5 == 0)) || (psVar5[1] == 0)) ||
             ((psVar5[8] == 0 || (lVar6 = lVar6 + 0x18, lVar8 = lVar8 + 0x60, psVar5[0x10] == 0))))
          goto LAB_0099c1f8;
        }
        if (bVar4) {
          *(undefined1 **)(lVar10 + 0x18) = lift_code_addr(LAB_0099c384);
          *(undefined4 *)(param_1 + 0xb8) = 0;
          return;
        }
      }
    }
LAB_0099c1f8:
    *(void **)(lVar10 + 0x18) = lift_code_addr((const void *)FUN_0099bfd8);
  }
  *(undefined4 *)(param_1 + 0xb8) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0099c1d4(0x89c1d4UL, (void *)static_cast<void (*)(long)>(&FUN_0099c1d4));
