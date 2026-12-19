#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlaySE_vag @ 0x5c6eb4

/* CSoundDriver_PlaySE_vag(unsigned int, unsigned char*, unsigned short, signed char, int*, int,
   int, int, int) */

int __thiscall
CSoundDriver_PlaySE_vag(CSoundDriver *self,undefined4 param_1,undefined8 param_2,uint param_4,char param_5,
          undefined8 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
          undefined4 param_10)

{
  int iVar1;
  uint uVar2;
  CSoundDriver *pCVar3;
  int iVar4;
  ulong uVar5;
  long lVar6;
  
  if (self != (CSoundDriver *)0x0) {
    uVar2 = *(uint *)(((unsigned char *)self) + 0x2f8);
    uVar5 = (ulong)(int)uVar2;
    if ((int)uVar2 < 8) {
      iVar4 = 0;
      pCVar3 = (CSoundDriver *)(((unsigned char *)self) + uVar5 * 0x48 + 0xf4);
      do {
        if (*(int *)pCVar3 == -1) {
          *(int *)(((unsigned char *)pCVar3) + -4) = 0;
          goto LAB_005c6fcc;
        }
        iVar1 = uVar2 + iVar4;
        iVar4 = iVar4 + 1;
        uVar5 = uVar5 + 1;
        pCVar3 = (CSoundDriver *)(((unsigned char *)pCVar3) + 0x48);
        *(int *)(((unsigned char *)self) + 0x2f8) = iVar1 + 1;
      } while (uVar2 + iVar4 != 8);
      *(undefined4 *)(((unsigned char *)self) + 0x2f8) = 1;
      if ((int)uVar2 < 2) {
        return 0;
      }
    }
    else {
      *(undefined4 *)(((unsigned char *)self) + 0x2f8) = 1;
    }
    pCVar3 = (CSoundDriver *)(((unsigned char *)self) + 0x13c);
    uVar5 = 1;
    do {
      if (*(int *)pCVar3 == -1) {
        uVar5 = uVar5 & 0xffffffff;
        pCVar3 = (CSoundDriver *)(((unsigned char *)self) + uVar5 * 0x48 + 0xf4);
        *(undefined4 *)(((unsigned char *)self) + uVar5 * 0x48 + 0xf0) = 0;
LAB_005c6fcc:
        *(int *)pCVar3 = -1;
        *(undefined8 *)(((unsigned char *)self) + uVar5 * 0x48 + 0xf8) = 0;
        iVar4 = *(int *)(((unsigned char *)self) + 0x2f8);
        *(int *)(((unsigned char *)self) + 0x2f8) = iVar4 + 1;
        if (iVar4 == 0) {
          return 0;
        }
        lVar6 = (long)iVar4;
        CSoundDriver_pspSasSetDefParam(((unsigned char *)self) + lVar6 * 0x48 + 0xb8,param_2,param_8);
        *(undefined4 *)(((unsigned char *)self) + lVar6 * 0x48 + 0xfc) = param_7;
        CSoundDriver_setSeVolumePan(self,iVar4,param_4 >> 8 & 0xff,param_4 & 0xff);
        if (((param_5 != '\0') && (iVar4 - 1U < 7)) &&
           (*(uint *)(((unsigned char *)self) + lVar6 * 0x48 + 0xd8) =
                 (*(int *)(((unsigned char *)self) + lVar6 * 0x48 + 0xd8) *
                 (uint)*(ushort *)(&DAT_00a10cec + (long)param_5 * 2)) / 0x10be,
           *(int *)(((unsigned char *)self) + lVar6 * 0x48 + 0xf4) != -1)) {
          pspSasSetPitch();
        }
        *(undefined4 *)(((unsigned char *)self) + lVar6 * 0x48 + 0xe0) = param_1;
        *(undefined4 *)(((unsigned char *)self) + lVar6 * 0x48 + 0xe4) = param_9;
        *(undefined4 *)(((unsigned char *)self) + lVar6 * 0x48 + 0xe8) = param_10;
        uVar2 = (decltype(uVar2))CSoundDriver_pspSasPlay(((unsigned char *)self) + lVar6 * 0x48 + 0xb8);
        *(uint *)(((unsigned char *)self) + lVar6 * 0x48 + 0xf4) = uVar2;
        if (uVar2 == 0xffffffff) {
          return iVar4;
        }
        Lib_SCRISoundManager_changeSEGamePan(uVar2 & 0xff,param_4 & 0xff);
        pspSasSetVolume(*(uint *)(((unsigned char *)self) + lVar6 * 0x48 + 0xf4));
        return iVar4;
      }
      iVar4 = (int)uVar5;
      uVar5 = uVar5 + 1;
      pCVar3 = (CSoundDriver *)(((unsigned char *)pCVar3) + 0x48);
      *(int *)(((unsigned char *)self) + 0x2f8) = iVar4 + 1;
    } while (uVar2 != uVar5);
  }
  return 0;
}


static lift_fn_register lift_reg_CSoundDriver_PlaySE_vag(0x4c6eb4UL, (void *)static_cast<int (*)(CSoundDriver *, undefined4, undefined8, uint, char, undefined8, undefined4, undefined4, undefined4, undefined4)>(&CSoundDriver_PlaySE_vag));
