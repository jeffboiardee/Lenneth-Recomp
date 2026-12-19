#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_1x2 @ 0x9b5094

void jpeg_idct_1x2(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  lVar3 = *(long *)(param_1 + 0x1b8) + -0x180;
  iVar2 = (int)param_3[8] * (*(int **)(param_2 + 0x58))[8];
  iVar1 = (int)*param_3 * **(int **)(param_2 + 0x58) + 0x1004;
  *(undefined1 *)(*param_4 + (param_5 & 0xffffffff)) =
       *(undefined1 *)(lVar3 + ((ulong)((uint)(iVar1 + iVar2) >> 3) & 0x3ff));
  *(undefined1 *)(param_4[1] + (param_5 & 0xffffffff)) =
       *(undefined1 *)(lVar3 + ((ulong)((uint)(iVar1 - iVar2) >> 3) & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_1x2(0x8b5094UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_1x2));
