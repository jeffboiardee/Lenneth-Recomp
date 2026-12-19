#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// allocAndDecodeN @ 0x4fead4

/* CDecompress_allocAndDecodeN(COMPHEADER const*, unsigned long*, int) */

uchar * CDecompress_allocAndDecodeN(COMPHEADER *param_1,ulong *param_2,int param_3)

{
  uchar *__ptr;
  ulong uVar1;
  COMPHEADER *pCVar2;
  int iVar3;
  
  pCVar2 = (COMPHEADER *)(param_1);
  if (0 < param_3) {
    iVar3 = param_3;
    do {
      if (*(int *)(((unsigned char *)pCVar2) + 0xc) == 0) goto LAB_004feb5c;
      iVar3 = iVar3 + -1;
      pCVar2 = (COMPHEADER *)(((unsigned char *)pCVar2) + *(int *)(((unsigned char *)pCVar2) + 0xc));
    } while (iVar3 != 0);
  }
  if (pCVar2 == (COMPHEADER *)0x0) {
LAB_004feb5c:
    __ptr = (uchar *)0x0;
  }
  else {
    __ptr = (uchar *)(malloc((long)*(int *)(((unsigned char *)pCVar2) + 8)));
    if (__ptr != (uchar *)0x0) {
      uVar1 = (decltype(uVar1))CDecompress_Decode(param_1,__ptr,param_3);
      if ((uVar1 & 1) == 0) {
        free(__ptr);
        __ptr = (uchar *)0x0;
      }
      if (param_2 != (ulong *)0x0) {
        *param_2 = (long)*(int *)(((unsigned char *)param_1) + 8);
      }
    }
  }
  return __ptr;
}


static lift_fn_register lift_reg_CDecompress_allocAndDecodeN(0x3fead4UL, (void *)static_cast<uchar * (*)(COMPHEADER *, ulong *, int)>(&CDecompress_allocAndDecodeN));
