#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_scvtf(...);
// AutoBindAnimationFromTbl @ 0x3e5724

/* CSprSSBP_AutoBindAnimationFromTbl(StSSAETbl const*, CSprSSBP::StInfoSSAE**, int,
   CSprSSBP::StAutoBindOption const*, void*) */

void __thiscall
CSprSSBP_AutoBindAnimationFromTbl__0x3e5724(CSprSSBP *self,StSSAETbl *param_1,StInfoSSAE **param_2,int param_3,
          StAutoBindOption *param_4,void *param_5)

{
  StAutoBindOption *pSVar1;
  Node *pNVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  StInfoSSAE *this_00;
  int iVar8;
  int iVar9;
  ulong uVar10;
  StSSAETbl *pSVar11;
  ulong uVar12;
  long lVar13;
  undefined8 uVar14;
  undefined8 local_68;
  
  memset(param_2,0,-(ulong)((uint)param_3 >> 0x1f) & 0xfffffff800000000 | (ulong)(uint)param_3 << 3)
  ;
  pSVar1 = (StAutoBindOption *)&local_68;
  if (param_4 != (StAutoBindOption *)0x0) {
    pSVar1 = (StAutoBindOption *)(param_4);
  }
  local_68 = 0;
  if (0 < param_3) {
    iVar3 = *(int *)pSVar1;
    uVar4 = *(uint *)(((unsigned char *)pSVar1) + 4);
    uVar12 = 0;
    do {
      bVar7 = false;
      pSVar11 = (StSSAETbl *)(((unsigned char *)param_1) + 8);
      iVar9 = -1;
      do {
        iVar8 = iVar9;
        if (*(long *)pSVar11 == 0) {
          if (!bVar7) {
            param_2[uVar12] = (StInfoSSAE *)0x0;
            goto LAB_003e57bc;
          }
          iVar9 = iVar8 + 1;
          goto LAB_003e5810;
        }
        uVar10 = (ulong)(byte)((unsigned char *)pSVar11)[-8];
        iVar9 = iVar8 + 1;
        pSVar11 = (StSSAETbl *)(((unsigned char *)pSVar11) + 0x128);
        bVar7 = (bool)(bVar7 | uVar12 == uVar10);
      } while (uVar12 != uVar10);
      if (uVar12 != uVar10) {
        iVar9 = iVar8 + 2;
      }
LAB_003e5810:
      pSVar11 = (StSSAETbl *)(((unsigned char *)param_1) + (long)iVar9 * 0x128);
      pNVar2 = (Node *)(param_5);
      if ((*(uint *)pSVar11 & 0x70000000) != 0) {
        pNVar2 = (Node *)0x0;
      }
      this_00 = (StInfoSSAE *)CSprSSBP_CreateSSAE(self,*(char **)(((unsigned char *)pSVar11) + 8),iVar3,pNVar2);
      lVar13 = 0;
      param_2[uVar12] = this_00;
      *(uint *)(((unsigned char *)this_00) + 0x30d4) = uVar4 & ((int)uVar4 >> 0x1f ^ 0xffffffffU);
      do {
        if (*(char **)(((unsigned char *)param_1) + lVar13 + (long)iVar9 * 0x128 + 0x28) == (char *)0x0) break;
        StInfoSSAE_AddAnime(this_00,*(char **)(((unsigned char *)param_1) + lVar13 + (long)iVar9 * 0x128 + 0x28),0);
        uVar5 = *(uint *)(((unsigned char *)pSVar11) + 0x18);
        uVar6 = *(uint *)(((unsigned char *)pSVar11) + 0x1c);
        lVar13 = lVar13 + 8;
        *(undefined4 *)(((unsigned char *)this_00) + 8) = 0;
        if ((int)uVar5 < 0) {
          uVar5 = uVar5 + 1;
        }
        if ((int)uVar6 < 0) {
          uVar6 = uVar6 + 1;
        }
        *(float *)(((unsigned char *)this_00) + 0x7c) = (float)((int)uVar5 >> 1);
        *(float *)(((unsigned char *)this_00) + 0x80) = (float)((int)uVar6 >> 1);
        *(float *)(((unsigned char *)this_00) + 0x70) = (float)-((int)uVar5 >> 1);
        *(float *)(((unsigned char *)this_00) + 0x74) = (float)-((int)uVar6 >> 1);
        *(undefined2 *)(((unsigned char *)this_00) + 5) = 0;
      } while (lVar13 != 0x100);
      uVar14 = (decltype(uVar14))NEON_scvtf(*(undefined8 *)(((unsigned char *)param_1) + (long)iVar9 * 0x128 + 0x10),4);
      *(undefined8 *)(((unsigned char *)this_00) + 0x3c) = uVar14;
      *(undefined4 *)(((unsigned char *)this_00) + 0x50) = *(undefined4 *)(((unsigned char *)this_00) + 0x44);
      *(undefined8 *)(((unsigned char *)this_00) + 0x48) = *(undefined8 *)(((unsigned char *)this_00) + 0x3c);
      iVar9 = *(int *)(((unsigned char *)param_1) + (long)iVar9 * 0x128 + 0x20);
      if ((-1 < iVar9) && (iVar9 < *(int *)(((unsigned char *)this_00) + 0xc4))) {
        *(int *)(((unsigned char *)this_00) + 0x24) = iVar9;
        *(int *)(((unsigned char *)this_00) + 0x38) = iVar9;
        StInfoSSAE_setAnimeInfo(this_00,iVar9);
      }
LAB_003e57bc:
      uVar12 = uVar12 + 1;
    } while (uVar12 != (uint)param_3);
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_AutoBindAnimationFromTbl__0x3e5724(0x2e5724UL, reinterpret_cast<void *>(&CSprSSBP_AutoBindAnimationFromTbl__0x3e5724));
