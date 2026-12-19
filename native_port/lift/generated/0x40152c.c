#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetAchievementID @ 0x40152c

/* fine_lib_Lib_GameCenterManager_SetAchievementID(char const*) */

void __thiscall
fine_lib_Lib_GameCenterManager_SetAchievementID(Lib_GameCenterManager *self,char *param_1)

{
  Lib_GameCenterManager *pLVar1;
  alignas(8) unsigned char LVar2[0x428];
  size_t sVar3;
  long lVar4;
  byte bVar5;
  size_t __n;
  Lib_GameCenterManager *pLVar6;
  size_t sVar7;
  lift_string bVar8;
  int iVar9;
  undefined1 *puVar10;
  Lib_GameCenterManager *__s2;
  uint uVar11;
  long lVar12;
  ulong uVar13;
  undefined1 auStack_88 [8];
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  lift_string_lift_string(((lift_string *)frame_80),param_1);
  bVar8 = ((unsigned char *)frame_80)[0];
  uVar11 = *(uint *)(((unsigned char *)self) + 4);
  if (uVar11 != 0) {
    uVar13 = 0;
    bVar5 = (byte)((unsigned char *)frame_80)[0] >> 1;
    __n = (ulong)bVar5;
    pLVar1 = (Lib_GameCenterManager *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      __n = (*((ulong *)((char *)frame_80 + 0x8)));
      pLVar1 = (*((Lib_GameCenterManager **)((char *)frame_80 + 0x10)));
    }
    do {
      lift_store(&LVar2, (uint64_t)(((unsigned char *)self)[uVar13 * 0x18 + 8]));
      sVar3 = (ulong)((byte)lift_load(&LVar2, 0, 1) >> 1);
      if (((byte)lift_load(&LVar2, 0, 1) & 1) != 0) {
        sVar3 = *(size_t *)(((unsigned char *)self) + uVar13 * 0x18 + 0x10);
      }
      if (__n == sVar3) {
        __s2 = (Lib_GameCenterManager *)(*(Lib_GameCenterManager **)(((unsigned char *)self) + uVar13 * 0x18 + 0x18));
        if (((byte)lift_load(&LVar2, 0, 1) & 1) == 0) {
          __s2 = (Lib_GameCenterManager *)(((unsigned char *)self) + uVar13 * 0x18 + 9);
        }
        pLVar6 = (Lib_GameCenterManager *)((ulong)((lift_string *)frame_80) | 1);
        sVar3 = (ulong)bVar5;
        sVar7 = __n;
        if (((*(byte *)&bVar8) & 1) == 0) {
          while( true ) {
            if (sVar7 == 0) goto LAB_0040173c;
            if ((*(unsigned char *)pLVar6) != (*(unsigned char *)__s2)) break;
            sVar3 = sVar3 - 1;
            __s2 = (Lib_GameCenterManager *)(((unsigned char *)__s2) + 1);
            pLVar6 = (Lib_GameCenterManager *)(((unsigned char *)pLVar6) + 1);
            sVar7 = sVar3;
          }
        }
        else if ((__n == 0) || (iVar9 = memcmp(pLVar1,__s2,__n), iVar9 == 0)) goto LAB_0040173c;
      }
      uVar13 = uVar13 + 1;
    } while (uVar13 < uVar11);
  }
  puVar10 = (undefined1 *)0x0;
  do {
    if (((byte)((unsigned char *)self)[(long)(puVar10 + 8)] & 1) == 0) {
      if ((byte)((unsigned char *)self)[(long)(puVar10 + 8)] >> 1 == 0) {
LAB_00401654:
        if (auStack_88 + -(long)self != puVar10) {
          uVar13 = (ulong)((byte)((unsigned char *)frame_80)[0] >> 1);
          pLVar1 = (Lib_GameCenterManager *)((ulong)((lift_string *)frame_80) | 1);
          if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
            uVar13 = (*((ulong *)((char *)frame_80 + 0x8)));
            pLVar1 = (*((Lib_GameCenterManager **)((char *)frame_80 + 0x10)));
          }
                    /* try { // try from 0040168c to 0040168f has its CatchHandler @ 00401780 */
          lift_string_assign((lift_string
                      *)(((unsigned char *)self) + (long)(puVar10 + 8)),(char *)pLVar1,uVar13);
          uVar11 = *(uint *)(((unsigned char *)self) + 4);
        }
        *(uint *)(((unsigned char *)self) + 4) = uVar11 + 1;
        break;
      }
    }
    else if (*(long *)(((unsigned char *)self) + (long)(puVar10 + 0x10)) == 0) goto LAB_00401654;
    puVar10 = (undefined1 *)(puVar10 + 0x18);
  } while (puVar10 != (undefined1 *)0x420);
                    /* try { // try from 0040169c to 004016b7 has its CatchHandler @ 00401788 */
  fine_lib_Lib_GameCenterManager_SaveGameCenterData(self);
  iVar9 = fine_lib_GooglePlayGamesManager_isSignInConnect();
  if (0 < iVar9) {
    fine_lib_GooglePlayGamesManager_GooglePlayGamesShowAchievementUnlock((void *)((lift_string *)frame_80));
  }
  lVar12 = 0;
  uVar11 = 0;
  do {
    lift_store(&LVar2, (uint64_t)(((unsigned char *)self)[lVar12 + 8]));
    uVar13 = (ulong)((byte)lift_load(&LVar2, 0, 1) >> 1);
    if (((byte)lift_load(&LVar2, 0, 1) & 1) != 0) {
      uVar13 = *(ulong *)(((unsigned char *)self) + lVar12 + 0x10);
    }
    if (uVar13 == 0x12) {
      pLVar1 = (Lib_GameCenterManager *)(((unsigned char *)self) + lVar12 + 9);
      if (((byte)lift_load(&LVar2, 0, 1) & 1) != 0) {
        pLVar1 = (Lib_GameCenterManager *)(*(Lib_GameCenterManager **)(((unsigned char *)self) + lVar12 + 0x18));
      }
      iVar9 = memcmp(pLVar1,"CgkI6M2Vg8gcEAIQLQ",0x12);
      if (iVar9 == 0) goto LAB_0040173c;
    }
    lVar12 = lVar12 + 0x18;
    if (uVar13 != 0) {
      uVar11 = uVar11 + 1;
    }
  } while (lVar12 != 0x420);
  if (0x2a < uVar11) {
                    /* try { // try from 0040172c to 0040173b has its CatchHandler @ 00401784 */
    fine_lib_Lib_GameCenterManager_SetAchievementID(self,"CgkI6M2Vg8gcEAIQLQ");
  }
LAB_0040173c:
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((Lib_GameCenterManager **)((char *)frame_80 + 0x10))));
  }
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_SetAchievementID(0x30152cUL, (void *)static_cast<void (*)(Lib_GameCenterManager *, char *)>(&fine_lib_Lib_GameCenterManager_SetAchievementID));
