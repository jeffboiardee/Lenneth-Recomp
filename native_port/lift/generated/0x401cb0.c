#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long lift_string___grow_by(...);
// CheckNotSendAchievementList @ 0x401cb0

/* fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList() */

void __thiscall
fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList__0x401cb0(Lib_GameCenterManager *self)

{
  size_t __n;
  Lib_GameCenterManager *__s1;
  byte bVar1;
  alignas(8) unsigned char LVar2[0x428];
  size_t sVar3;
  long lVar4;
  long lVar5;
  Lib_GameCenterManager *pLVar6;
  size_t sVar7;
  ulong *puVar8;
  ulong *puVar9;
  int iVar10;
  GooglePlayGamesManager *this_00;
  ulong uVar11;
  uint uVar12;
  undefined1 *puVar13;
  Lib_GameCenterManager *__s2;
  ulong uVar14;
  byte *pbVar15;
  ulong *puVar16;
  ulong uVar17;
  ulong *puVar18;
  ulong *local_b0;
  ulong *puStack_a8;
  ulong *local_a0;
    alignas(8) unsigned char frame_98[0x18];
  ulong *local_80;
  ulong *puStack_78;
  ulong *local_70;
  long local_68;
  
  lVar5 = tpidr_el0;
  local_68 = *(long *)(lVar5 + 0x28);
  this_00 = (GooglePlayGamesManager *)fine_lib_GooglePlayGamesManager_isSignInConnect();
  if ((long)(uintptr_t)this_00 < 1) goto LAB_00402184;
  puStack_a8 = (ulong *)0x0;
  local_a0 = (ulong *)0x0;
  local_b0 = (ulong *)0x0;
                    /* try { // try from 00401cf4 to 00401cfb has its CatchHandler @ 004021e8 */
  fine_lib_GooglePlayGamesManager_GooglePlayGamesGetAchievementList(this_00);
  if (((ulong)local_b0 & 1) != 0) {
    *(undefined1 *)local_a0 = 0;
    puStack_a8 = (ulong *)0x0;
    if (((ulong)local_b0 & 1) != 0) {
      lift_delete(local_a0);
    }
  }
  local_a0 = (ulong *)(local_70);
  puVar8 = (ulong *)(puStack_78);
  puVar9 = (ulong *)(local_80);
  puStack_a8 = (ulong *)(puStack_78);
  local_b0 = (ulong *)(local_80);
  local_80 = (ulong *)0x0;
  puStack_78 = (ulong *)0x0;
  local_70 = (ulong *)0x0;
  puVar18 = (ulong *)((ulong)&local_b0 | 1);
  puVar16 = (ulong *)((ulong)puVar9 >> 1 & 0x7f);
  if (((ulong)puVar9 & 1) != 0) {
    puVar18 = (ulong *)(local_a0);
    puVar16 = (ulong *)(puVar8);
  }
  (*((ulong *)((char *)frame_98 + 0x8))) = 0;
  (*((undefined1 **)((char *)frame_98 + 0x10))) = (undefined1 *)0x0;
  (*((ulong *)((char *)frame_98 + 0x0))) = 0;
  if (puVar16 == (ulong *)0x0) {
    uVar12 = 0;
  }
  else {
    uVar12 = 0;
    do {
      puVar9 = (ulong *)(puStack_78);
      puVar13 = (*((undefined1 **)((char *)frame_98 + 0x10)));
      uVar11 = (*((ulong *)((char *)frame_98 + 0x8)));
      uVar17 = *puVar18;
      uVar14 = (ulong)(uVar12 >> 1);
      if ((byte)uVar17 == 0x2c) {
        if ((uVar12 & 1) != 0) {
          uVar14 = (*((ulong *)((char *)frame_98 + 0x8)));
        }
        if (uVar14 != 0) {
          if (puStack_78 == local_70) {
            lift_vector_push_back<lift_string>((void
                        *)&local_80,(void *)((ulong *)((char *)frame_98 + 0x0)));
          }
          else {
            *puStack_78 = 0;
            puStack_78[1] = 0;
            puStack_78[2] = 0;
            if (((*((ulong *)((char *)frame_98 + 0x0))) & 1) == 0) {
              puStack_78[2] = (ulong)(*((undefined1 **)((char *)frame_98 + 0x10)));
              puStack_78[1] = (*((ulong *)((char *)frame_98 + 0x8)));
              *puStack_78 = (*((ulong *)((char *)frame_98 + 0x0)));
            }
            else {
              if (0xffffffffffffffef < (*((ulong *)((char *)frame_98 + 0x8)))) {
                    /* try { // try from 004021b4 to 004021bb has its CatchHandler @ 004021c8 */
                    /* WARNING: Subroutine does not return */
                lift_unreachable();
              }
              if ((*((ulong *)((char *)frame_98 + 0x8))) < 0x17) {
                pbVar15 = (byte *)((long)puStack_78 + 1);
                *(byte *)puStack_78 = (byte)((int)(*((ulong *)((char *)frame_98 + 0x8))) << 1);
                if ((*((ulong *)((char *)frame_98 + 0x8))) != 0) goto LAB_00401ec8;
              }
              else {
                uVar14 = (*((ulong *)((char *)frame_98 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 00401eb0 to 00401eb7 has its CatchHandler @ 004021d4 */
                pbVar15 = (byte *)(lift_new(uVar14));
                puVar9[1] = uVar11;
                puVar9[2] = (ulong)pbVar15;
                *puVar9 = uVar14 | 1;
LAB_00401ec8:
                memcpy(pbVar15,puVar13,uVar11);
              }
              pbVar15[uVar11] = 0;
            }
            puStack_78 = (ulong *)(puVar9 + 3);
          }
        }
        if (((*((ulong *)((char *)frame_98 + 0x0))) & 1) == 0) {
          (*((ulong *)((char *)frame_98 + 0x0))) = (*((ulong *)((char *)frame_98 + 0x0))) & 0xffffffffffff0000;
        }
        else {
          *(*((undefined1 **)((char *)frame_98 + 0x10))) = 0;
          (*((ulong *)((char *)frame_98 + 0x8))) = 0;
        }
      }
      else {
        if ((uVar12 & 1) == 0) {
          uVar11 = 0x16;
          if (uVar14 != 0x16) goto LAB_00401e00;
LAB_00401e20:
                    /* try { // try from 00401e20 to 00401e6f has its CatchHandler @ 004021f8 */
          lift_string___grow_by((lift_string
                      *)((ulong *)((char *)frame_98 + 0x0)),uVar11,1,uVar11,uVar11,0,0);
          if (((*((ulong *)((char *)frame_98 + 0x0))) & 1) != 0) goto LAB_00401e04;
LAB_00401e44:
          (*((ulong *)((char *)frame_98 + 0x0))) = CONCAT71((*((ulong *)((char *)frame_98 + 0x0)))._1_7_,(char)uVar14 * '\x02' + '\x02');
          puVar13 = (undefined1 *)((ulong)((ulong *)((char *)frame_98 + 0x0)) | 1);
        }
        else {
          uVar11 = ((*((ulong *)((char *)frame_98 + 0x0))) & 0xfffffffffffffffe) - 1;
          uVar14 = (*((ulong *)((char *)frame_98 + 0x8)));
          if ((*((ulong *)((char *)frame_98 + 0x8))) == uVar11) goto LAB_00401e20;
LAB_00401e00:
          if ((uVar12 & 1) == 0) goto LAB_00401e44;
LAB_00401e04:
          (*((ulong *)((char *)frame_98 + 0x8))) = uVar14 + 1;
          puVar13 = (*((undefined1 **)((char *)frame_98 + 0x10)));
        }
        puVar13[uVar14] = (byte)uVar17;
        (puVar13 + uVar14)[1] = 0;
      }
      uVar12 = (uint)(byte)(*((ulong *)((char *)frame_98 + 0x0)))._0_1_;
      puVar16 = (ulong *)((long)puVar16 + -1);
      puVar18 = (ulong *)((long)puVar18 + 1);
    } while (puVar16 != (ulong *)0x0);
  }
  puVar18 = (ulong *)(puStack_78);
  puVar13 = (*((undefined1 **)((char *)frame_98 + 0x10)));
  uVar17 = (*((ulong *)((char *)frame_98 + 0x8)));
  uVar14 = (ulong)(uVar12 >> 1);
  if ((uVar12 & 1) != 0) {
    uVar14 = (*((ulong *)((char *)frame_98 + 0x8)));
  }
  if (uVar14 != 0) {
    if (puStack_78 == local_70) {
                    /* try { // try from 00401f44 to 00401f4f has its CatchHandler @ 004021d0 */
      lift_vector_push_back<lift_string>((void
                  *)&local_80,(void *)((ulong *)((char *)frame_98 + 0x0)));
    }
    else {
      *puStack_78 = 0;
      puStack_78[1] = 0;
      puStack_78[2] = 0;
      if (((*((ulong *)((char *)frame_98 + 0x0))) & 1) == 0) {
        puStack_78[2] = (ulong)(*((undefined1 **)((char *)frame_98 + 0x10)));
        puStack_78[1] = (*((ulong *)((char *)frame_98 + 0x8)));
        *puStack_78 = (*((ulong *)((char *)frame_98 + 0x0)));
      }
      else {
        if (0xffffffffffffffef < (*((ulong *)((char *)frame_98 + 0x8)))) {
                    /* try { // try from 004021c0 to 004021c7 has its CatchHandler @ 004021cc */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        if ((*((ulong *)((char *)frame_98 + 0x8))) < 0x17) {
          pbVar15 = (byte *)((long)puStack_78 + 1);
          *(byte *)puStack_78 = (byte)((int)(*((ulong *)((char *)frame_98 + 0x8))) << 1);
          if ((*((ulong *)((char *)frame_98 + 0x8))) != 0) goto LAB_00401fa0;
        }
        else {
          uVar14 = (*((ulong *)((char *)frame_98 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 00401f88 to 00401f8f has its CatchHandler @ 004021cc */
          pbVar15 = (byte *)(lift_new(uVar14));
          puVar18[1] = uVar17;
          puVar18[2] = (ulong)pbVar15;
          *puVar18 = uVar14 | 1;
LAB_00401fa0:
          memcpy(pbVar15,puVar13,uVar17);
        }
        pbVar15[uVar17] = 0;
      }
      puStack_78 = (ulong *)(puVar18 + 3);
    }
  }
  if (*(int *)(((unsigned char *)self) + 4) != 0) {
    uVar14 = 0;
    do {
      puVar18 = (ulong *)(local_80);
      lVar4 = (long)puStack_78 - (long)local_80;
      if (lVar4 != 0) {
        uVar17 = 0;
        lift_store(&LVar2, (uint64_t)(((unsigned char *)self)[uVar14 * 0x18 + 8]));
        __n = (ulong)((byte)lift_load(&LVar2, 0, 1) >> 1);
        if (((byte)lift_load(&LVar2, 0, 1) & 1) != 0) {
          __n = *(size_t *)(((unsigned char *)self) + uVar14 * 0x18 + 0x10);
        }
        do {
          puVar16 = (ulong *)(puVar18 + uVar17 * 3);
          bVar1 = *(unsigned char *)puVar16;
          sVar3 = (ulong)(bVar1 >> 1);
          if ((bVar1 & 1) != 0) {
            sVar3 = puVar16[1];
          }
          if (__n == sVar3) {
            __s2 = (Lib_GameCenterManager *)puVar18[uVar17 * 3 + 2];
            __s1 = (Lib_GameCenterManager *)(((unsigned char *)self) + uVar14 * 0x18 + 9);
            if (((byte)lift_load(&LVar2, 0, 1) & 1) != 0) {
              __s1 = (Lib_GameCenterManager *)(*(Lib_GameCenterManager **)(((unsigned char *)self) + uVar14 * 0x18 + 0x18));
            }
            if ((bVar1 & 1) == 0) {
              __s2 = (Lib_GameCenterManager *)((long)puVar16 + 1);
            }
            pLVar6 = (Lib_GameCenterManager *)(((unsigned char *)self) + uVar14 * 0x18 + 9);
            sVar3 = (ulong)((byte)lift_load(&LVar2, 0, 1) >> 1);
            sVar7 = __n;
            if (((byte)lift_load(&LVar2, 0, 1) & 1) == 0) {
              while( true ) {
                if (sVar7 == 0) goto LAB_00401fd8;
                if ((*(unsigned char *)pLVar6) != (*(unsigned char *)__s2)) break;
                sVar3 = sVar3 - 1;
                __s2 = (Lib_GameCenterManager *)(((unsigned char *)__s2) + 1);
                pLVar6 = (Lib_GameCenterManager *)(((unsigned char *)pLVar6) + 1);
                sVar7 = sVar3;
              }
            }
            else if ((__n == 0) || (iVar10 = memcmp(__s1,__s2,__n), iVar10 == 0)) goto LAB_00401fd8;
          }
          uVar17 = (ulong)((int)uVar17 + 1);
        } while (uVar17 < (ulong)((lVar4 >> 3) * -0x5555555555555555));
      }
                    /* try { // try from 00401ff8 to 00402017 has its CatchHandler @ 004021fc */
      iVar10 = fine_lib_GooglePlayGamesManager_isSignInConnect();
      if (0 < iVar10) {
        fine_lib_GooglePlayGamesManager_GooglePlayGamesShowAchievementUnlock((void *)(((unsigned char *)self) + uVar14 * 0x18 + 8));
      }
LAB_00401fd8:
      uVar14 = uVar14 + 1;
    } while (uVar14 < *(uint *)(((unsigned char *)self) + 4));
  }
  if ((long)puStack_78 - (long)local_80 == 0x408) {
                    /* try { // try from 00402100 to 0040210f has its CatchHandler @ 004021d0 */
    fine_lib_Lib_GameCenterManager_SetAchievementID(self,"CgkI6M2Vg8gcEAIQLQ");
  }
  if (((*((ulong *)((char *)frame_98 + 0x0))) & 1) != 0) {
    lift_delete((*((undefined1 **)((char *)frame_98 + 0x10))));
  }
  puVar18 = (ulong *)(local_80);
  if (local_80 != (ulong *)0x0) {
    if (puStack_78 != local_80) {
      bVar1 = (byte)puStack_78[-3];
      puVar9 = (ulong *)(puStack_78 + -3);
      puVar16 = (ulong *)(puStack_78);
      while( true ) {
        puVar8 = (ulong *)(puVar9);
        if ((bVar1 & 1) != 0) {
          lift_delete((void *)puVar16[-1]);
        }
        if (puVar18 == puVar8) break;
        bVar1 = (byte)puVar8[-3];
        puVar9 = (ulong *)(puVar8 + -3);
        puVar16 = (ulong *)(puVar8);
      }
    }
    puStack_78 = (ulong *)(puVar18);
    lift_delete(local_80);
  }
  if (((ulong)local_b0 & 1) != 0) {
    lift_delete(local_a0);
  }
LAB_00402184:
  if (*(long *)(lVar5 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList(0x301cb0UL, (void *)static_cast<void (*)(Lib_GameCenterManager *)>(&fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList__0x401cb0));
