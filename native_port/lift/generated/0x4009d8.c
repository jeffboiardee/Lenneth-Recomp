#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopSEGame @ 0x4009d8

/* fine_lib_Lib_CRISoundManager_stopSEGame(int) */

void __thiscall fine_lib_Lib_CRISoundManager_stopSEGame(Lib_CRISoundManager *self,int param_1)

{
  int iVar1;
  long lVar2;
  Lib_CRISoundManager *pLVar3;
  
  if (*(int *)(((unsigned char *)self) + 0x120) == param_1) {
    lVar2 = 0;
  }
  else if (*(int *)(((unsigned char *)self) + 0x124) == param_1) {
    lVar2 = 1;
  }
  else if (*(int *)(((unsigned char *)self) + 0x128) == param_1) {
    lVar2 = 2;
  }
  else if (*(int *)(((unsigned char *)self) + 300) == param_1) {
    lVar2 = 3;
  }
  else if (*(int *)(((unsigned char *)self) + 0x130) == param_1) {
    lVar2 = 4;
  }
  else if (*(int *)(((unsigned char *)self) + 0x134) == param_1) {
    lVar2 = 5;
  }
  else if (*(int *)(((unsigned char *)self) + 0x138) == param_1) {
    lVar2 = 6;
  }
  else if (*(int *)(((unsigned char *)self) + 0x13c) == param_1) {
    lVar2 = 7;
  }
  else if (*(int *)(((unsigned char *)self) + 0x140) == param_1) {
    lVar2 = 8;
  }
  else if (*(int *)(((unsigned char *)self) + 0x144) == param_1) {
    lVar2 = 9;
  }
  else if (*(int *)(((unsigned char *)self) + 0x148) == param_1) {
    lVar2 = 10;
  }
  else if (*(int *)(((unsigned char *)self) + 0x14c) == param_1) {
    lVar2 = 0xb;
  }
  else if (*(int *)(((unsigned char *)self) + 0x150) == param_1) {
    lVar2 = 0xc;
  }
  else if (*(int *)(((unsigned char *)self) + 0x154) == param_1) {
    lVar2 = 0xd;
  }
  else if (*(int *)(((unsigned char *)self) + 0x158) == param_1) {
    lVar2 = 0xe;
  }
  else {
    if (*(int *)(((unsigned char *)self) + 0x15c) != param_1) {
      return;
    }
    lVar2 = 0xf;
  }
  pLVar3 = (Lib_CRISoundManager *)(((unsigned char *)self) + lVar2 * 8 + 0xa0);
  iVar1 = criAtomExPlayer_GetStatus(*(undefined8 *)pLVar3);
  if (iVar1 == 2) {
    criAtomExPlayer_Stop(*(undefined8 *)pLVar3);
  }
  do {
    iVar1 = criAtomExPlayer_GetStatus(*(undefined8 *)pLVar3);
    criAtomEx_ExecuteMain();
  } while (iVar1 == 2);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_stopSEGame(0x3009d8UL, (void *)static_cast<void (*)(Lib_CRISoundManager *, int)>(&fine_lib_Lib_CRISoundManager_stopSEGame));
