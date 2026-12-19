#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSeVolumePan @ 0x5c71ac

/* CSoundDriver_setSeVolumePan(int, int, int) */

void __thiscall CSoundDriver_setSeVolumePan(CSoundDriver *self,int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  CSoundDriver *pCVar5;
  uint uVar6;
  
  if (self != (CSoundDriver *)0x0) {
    uVar6 = (param_2 & 0xffU) * 0x1000;
    uVar4 = uVar6 / 0x7f;
    uVar6 = uVar4 + (uVar6 - uVar4 >> 1) >> 6;
    pCVar5 = (CSoundDriver *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xf0);
    *(uint *)pCVar5 = uVar6;
    if (*(int *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xfc) != 0) {
      iVar2 = uVar6 * *(int *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xfc);
      iVar3 = iVar2 + 0x7fff;
      if (-1 < iVar2) {
        iVar3 = iVar2;
      }
      uVar6 = iVar3 >> 0xf;
      *(uint *)pCVar5 = uVar6;
    }
    iVar3 = xpLibgte_rsin(0x203);
    uVar6 = iVar3 * uVar6;
    uVar4 = uVar6 + 0xfff;
    if (-1 < (int)uVar6) {
      uVar4 = uVar6;
    }
    *(short *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xba) = (short)(uVar4 >> 0xc);
    uVar4 = *(uint *)pCVar5;
    iVar3 = xpLibgte_rcos(0x203);
    uVar1 = *(uint *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xf4);
    uVar4 = iVar3 * uVar4;
    uVar6 = uVar4 + 0xfff;
    if (-1 < (int)uVar4) {
      uVar6 = uVar4;
    }
    *(short *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xb8) = (short)(uVar6 >> 0xc);
    if (uVar1 != 0xffffffff) {
      Lib_SCRISoundManager_changeSEGamePan(uVar1 & 0xff,param_3);
      pspSasSetVolume(*(uint *)(((unsigned char *)self) + (long)param_1 * 0x48 + 0xf4));
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_CSoundDriver_setSeVolumePan(0x4c71acUL, (void *)static_cast<void (*)(CSoundDriver *, int, int, int)>(&CSoundDriver_setSeVolumePan));
