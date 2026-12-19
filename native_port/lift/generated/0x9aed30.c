#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_2x2 @ 0x9aed30

void jpeg_idct_2x2(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  int *piVar6;
  long lVar7;
  
  piVar6 = (int *)(*(int **)(param_2 + 0x58));
  param_5 = param_5 & 0xffffffff;
  lVar5 = *(long *)(param_1 + 0x1b8) + -0x180;
  lVar7 = *param_4;
  iVar1 = (int)*param_3 * *piVar6 + 0x1004;
  iVar2 = (int)param_3[1] * piVar6[1] + (int)param_3[9] * piVar6[9];
  iVar3 = iVar1 + (int)param_3[8] * piVar6[8];
  iVar4 = (int)param_3[1] * piVar6[1] - (int)param_3[9] * piVar6[9];
  iVar1 = iVar1 - (int)param_3[8] * piVar6[8];
  *(undefined1 *)(lVar7 + param_5) =
       *(undefined1 *)(lVar5 + ((ulong)((uint)(iVar3 + iVar2) >> 3) & 0x3ff));
  *(undefined1 *)(lVar7 + param_5 + 1) =
       *(undefined1 *)(lVar5 + ((ulong)((uint)(iVar3 - iVar2) >> 3) & 0x3ff));
  lVar7 = param_4[1];
  *(undefined1 *)(lVar7 + param_5) =
       *(undefined1 *)(lVar5 + ((ulong)((uint)(iVar1 + iVar4) >> 3) & 0x3ff));
  *(undefined1 *)(lVar7 + param_5 + 1) =
       *(undefined1 *)(lVar5 + ((ulong)((uint)(iVar1 - iVar4) >> 3) & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_2x2(0x8aed30UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_2x2));
