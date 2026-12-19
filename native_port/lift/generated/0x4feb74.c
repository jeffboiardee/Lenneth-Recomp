#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Decode @ 0x4feb74

/* CDecompress_Decode(COMPHEADER const*, unsigned char*, int) */

uint CDecompress_Decode(COMPHEADER *param_1,uchar *param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  uchar *puVar5;
  
  uVar4 = (decltype(uVar4))CDecompress_DecodeSub(param_1,param_2,param_3);
  if ((uVar4 & 1) == 0) goto switchD_004febd0_caseD_4;
  uVar3 = *(uint *)param_2;
  piVar1 = (int *)(param_2 + 4);
  piVar2 = (int *)(piVar1);
  if ((uVar3 & 8) != 0) {
    piVar2 = (int *)(param_2 + 0x10);
  }
  if (*piVar2 != 0x30) goto switchD_004febd0_caseD_4;
  switch(uVar3) {
  case 0:
  case 8:
    if ((uVar3 >> 3 & 1) != 0) goto switchD_004febd0_caseD_9;
    goto LAB_004febf8;
  case 1:
  case 2:
  case 3:
    goto switchD_004febd0_caseD_1;
  default:
    goto switchD_004febd0_caseD_4;
  case 9:
switchD_004febd0_caseD_9:
    if ((((0x400 < *(ushort *)(param_2 + 8)) || (0x200 < *(ushort *)(param_2 + 10))) ||
        (*(short *)(param_2 + 0xc) < 1)) ||
       ((0x800 < *(short *)(param_2 + 0xc) || (0x7ff < (ushort)(*(short *)(param_2 + 0xe) - 1U)))))
    goto switchD_004febd0_caseD_4;
switchD_004febd0_caseD_1:
    piVar2 = (int *)0x0;
    if ((uVar3 & 8) != 0) {
      piVar2 = (int *)(piVar1);
    }
    if ((uVar3 >> 3 & 1) == 0) {
LAB_004febf8:
      puVar5 = (uchar *)(param_2 + 8);
    }
    else if (*piVar2 == 0) {
      puVar5 = (uchar *)((long)piVar1 +
                        (ulong)((int)(short)piVar2[2] * (int)*(short *)((long)piVar2 + 10) * 2 +
                               0x10));
    }
    else {
      puVar5 = (uchar *)((long)piVar1 + (ulong)(*piVar2 + 4));
    }
    if ((*(ushort *)(puVar5 + 8) < 0x801) && (*(ushort *)(puVar5 + 10) < 0x801)) {
      VtxCheck_changeToTim((VtxCheck *)param_2);
    }
switchD_004febd0_caseD_4:
    return uVar4 & 1;
  }
}


static lift_fn_register lift_reg_CDecompress_Decode(0x3feb74UL, (void *)static_cast<uint (*)(COMPHEADER *, uchar *, int)>(&CDecompress_Decode));
