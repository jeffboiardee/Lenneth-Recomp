#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_2x1 @ 0x9b3568

void jpeg_idct_2x1(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  int iVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  
  lVar3 = *(long *)(param_1 + 0x1b8) + -0x180;
  lVar4 = *param_4;
  iVar2 = (int)param_3[1] * (*(int **)(param_2 + 0x58))[1];
  iVar1 = (int)*param_3 * **(int **)(param_2 + 0x58) + 0x1004;
  *(undefined1 *)(lVar4 + (param_5 & 0xffffffff)) =
       *(undefined1 *)(lVar3 + ((ulong)((uint)(iVar1 + iVar2) >> 3) & 0x3ff));
  *(undefined1 *)(lVar4 + (param_5 & 0xffffffff) + 1) =
       *(undefined1 *)(lVar3 + ((ulong)((uint)(iVar1 - iVar2) >> 3) & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_2x1(0x8b3568UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_2x1));
