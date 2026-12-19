#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e9fe4(long param_1);
// setTexClut @ 0x4e8018

/* XpTexClutMgr_Impl_setTexClut(xpLibgpu::xpDrawEnv*, int, XP_COLOR_MODE, bool, unsigned int
   const*, void const*, unsigned int, unsigned int) */

byte __thiscall
XpTexClutMgr_Impl_setTexClut(XpTexClutMgr_Impl *self,long param_1,uint param_2,uint param_4,uint param_5,long param_6,
          ulong *param_7,uint param_8,uint param_9)

{
  undefined *puVar1;
  XpTexClutMgr_Impl *pXVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  long lVar6;
  bool bVar7;
  uint uVar8;
  int iVar9;
  ulong uVar10;
  uint *puVar11;
  undefined8 uVar12;
  ulong *puVar13;
  uint uVar14;
  ulong *puVar15;
  ulong *puVar16;
  uint uVar17;
  byte bVar18;
  int iVar19;
  ulong uVar20;
  uint uVar21;
  undefined4 uVar22;
  undefined8 *puVar23;
  long *plVar24;
  uint uVar25;
  undefined *puVar26;
  ulong *puVar27;
  uint uVar28;
  long lVar29;
  ulong uVar30;
  ulong uVar31;
  uint uVar32;
  ulong uVar33;
  uint uVar34;
  long lVar35;
  long lVar36;
  undefined4 *puVar37;
  XpTexClutMgr_Impl *pXVar38;
  ulong uVar39;
  ulong *puVar40;
  ulong uVar41;
  long lVar42;
  XpTexClutMgr_Impl *pXVar43;
  unsigned char XVar44;
  XpTexClutMgr_Impl *pXVar45;
  ushort uVar46;
  ushort uVar47;
  ushort uVar48;
  ushort uVar49;
  int iVar50;
  uint6 uVar51;
  uint6 uVar52;
  ulong uVar53;
  ulong uVar54;
  uint7 uVar55;
  uint7 uVar56;
  uint3 uVar57;
  uint3 uVar58;
  int local_a4;
  uint local_84;
  undefined2 local_70;
  undefined2 local_6e;
  undefined4 local_6c;
  long local_68;
  
  lVar6 = tpidr_el0;
  local_68 = *(long *)(lVar6 + 0x28);
  bVar18 = 0;
  if (4 < param_4) goto switchD_004e80a0_caseD_3;
  uVar46 = 0;
  uVar39 = 0;
  uVar33 = 0;
  uVar20 = 0;
  uVar10 = (ulong)((param_2 & 0x3f) << 4);
  uVar21 = param_2 >> 6 & 0x1ff;
  uVar25 = *(ushort *)(param_1 + 4) & 0x1f;
  uVar8 = 0x100;
  switch(param_4) {
  case 0:
    if (*(char *)(param_1 + 0x1a) == '\0') {
      uVar46 = 0;
      uVar39 = 0;
      uVar33 = 0;
      uVar20 = 0;
      bVar18 = 0;
      uVar8 = 0;
    }
    else {
      uVar46 = *(ushort *)(param_1 + 0x18);
      bVar18 = 0;
      uVar20 = (ulong)((uint)*(ushort *)(param_1 + 6) + ((int)*(short *)(param_1 + 0x12) >> 2));
      uVar33 = (ulong)((uint)*(ushort *)(param_1 + 0x14) + (uint)*(ushort *)(param_1 + 8));
      uVar39 = (ulong)(uint)((int)*(short *)(param_1 + 0x16) >> 2);
      uVar8 = 0x300;
    }
    break;
  case 2:
    uVar46 = 0;
    uVar39 = 0;
    uVar33 = 0;
    uVar20 = 0;
    bVar18 = 0;
    uVar8 = 0x200;
    uVar5 = 3;
    if (-1 < (int)param_2) {
      uVar5 = uVar25;
    }
    uVar25 = 0xd0;
    if (-1 < (int)param_2) {
      uVar25 = 0xf0;
    }
    uVar10 = (ulong)uVar25;
    uVar21 = 0x3f;
    uVar25 = uVar5;
    break;
  case 3:
    goto switchD_004e80a0_caseD_3;
  case 4:
    uVar46 = 0;
    uVar39 = 0;
    uVar33 = 0;
    uVar20 = 0;
    uVar8 = 0x100;
    uVar10 = 0xd0;
    uVar21 = 0x3e;
    bVar18 = 1;
  }
  bVar3 = *(byte *)(param_1 + 0x20);
  pXVar45 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + (ulong)uVar21 * 0x10 + 0xca810);
  pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xf4c18);
  pXVar43 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xcc808);
  uVar5 = ((uint)(uVar10 >> 4) | uVar21 << 6) << 0x10 | (uint)bVar3 << 0xe | uVar8 |
          (param_5 & 1) << 7;
  lVar29 = 0x1389;
  pXVar38 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)pXVar45);
  while ((unsigned char *)pXVar38 != ((unsigned char *)self) + (ulong)uVar21 * 0x10 + 0xca808) {
    if (*(uint *)(((unsigned char *)pXVar38) + 0x28) == uVar5) goto LAB_004e8300;
    lVar29 = lVar29 + -1;
    if ((lVar29 == 0) ||
       (bVar7 = pXVar38 == *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar38) + 8),
       pXVar38 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar38) + 8), bVar7)) break);
  }
  pXVar38 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xcc810));
  if ((pXVar38 != pXVar43) || (*(XpTexClutMgr_Impl **)pXVar43 != pXVar43)) {
    lVar29 = *(long *)pXVar38;
    plVar24 = (long *)(*(long **)(((unsigned char *)pXVar38) + 8));
    *(long **)(lVar29 + 8) = plVar24;
    *plVar24 = lVar29;
    *(XpTexClutMgr_Impl **)pXVar38 = pXVar38;
    *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar38) + 8) = pXVar38;
    *(uint *)(((unsigned char *)pXVar38) + 0x28) = uVar5;
    *(uint64_t *)&DAT_00c25ee8 = (uint64_t)(lift_load(&DAT_00c25ee8, 0, 8) + 1);
    *(ulong *)(((unsigned char *)pXVar38) + 0x20) = *(ulong *)(((unsigned char *)pXVar38) + 0x20) & 0x3ff | (*(int64_t *)&DAT_00c25ee8) * 0x400;
    if (uVar8 != 0x200) {
      uVar5 = uVar8 >> 8;
      if (param_6 == 0) {
        iVar9 = 0x10;
        if ((uVar5 != 0) && (uVar5 != 3)) {
          iVar9 = (uint)(uVar8 == 0x100) << 8;
        }
        uVar8 = (decltype(uVar8))XpPs1VRam_storeClut32(iVar9,(int)uVar10,uVar21,bVar3 != 0,(bool)((byte)param_5 & 1),
                           (uint *)(((unsigned char *)pXVar38) + 0x34));
        *(uint *)(((unsigned char *)pXVar38) + 0x2c) = *(uint *)(((unsigned char *)pXVar38) + 0x2c) | uVar8 & 1;
      }
      else {
        uVar10 = 0;
        if (uVar5 != 0) goto LAB_004e8270;
        while (uVar10 < 0x10) {
          while( true ) {
            lVar29 = uVar10 * 4;
            uVar10 = uVar10 + 1;
            *(undefined4 *)(((unsigned char *)pXVar38) + lVar29 + 0x34) = *(undefined4 *)(param_6 + lVar29);
            if (uVar5 == 0) break;
LAB_004e8270:
            uVar30 = 0x10;
            if (uVar5 != 3) {
              uVar30 = (ulong)(uVar8 == 0x100) << 8;
            }
            if (uVar30 <= uVar10) goto LAB_004e82ec;
          }
        }
      }
    }
LAB_004e82ec:
    puVar23 = (undefined8 *)(*(undefined8 **)pXVar45);
    *(undefined8 **)(((unsigned char *)pXVar38) + 8) = puVar23;
    *puVar23 = (undefined8)(pXVar38);
    *(XpTexClutMgr_Impl **)pXVar38 = ((unsigned char *)self) + (ulong)uVar21 * 0x10 + 0xca808;
    *(XpTexClutMgr_Impl **)pXVar45 = pXVar38;
LAB_004e8300:
    if (*(char *)(param_1 + 0x31) == '\0') {
      bVar7 = ((unsigned char *)self)[0xf4ccc] != (unsigned char)0x1;
    }
    else {
      bVar7 = true;
    }
    bVar3 = bVar18 | bVar7;
    uVar21 = *(uint *)(((unsigned char *)pXVar38) + 0x28) >> 8 & 0xf;
    if ((bVar3 & uVar21 != 2) == 0) {
      uVar21 = 2;
    }
    uVar8 = (uint)uVar39;
    if ((bVar3 == 1) && (uVar21 < 2)) {
      lVar29 = 0x1389;
      pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4820));
      while ((unsigned char *)pXVar45 != ((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4818) {
        if (((uVar21 == (byte)((unsigned char *)pXVar45)[0x38]) && (*(long *)(((unsigned char *)pXVar45) + 0x40) == 0)) &&
           (*(ulong **)(((unsigned char *)pXVar45) + 0x48) == param_7)) goto LAB_004e86b8;
        lVar29 = lVar29 + -1;
        if ((lVar29 == 0) ||
           (bVar7 = pXVar45 == *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8),
           pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8), bVar7)) break);
      }
    }
    else {
      pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4820));
      if (uVar21 < 3) {
        lVar29 = 0x1389;
        while ((unsigned char *)pXVar45 != ((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4818) {
          if ((*(long *)(((unsigned char *)pXVar38) + 0x20) == *(long *)(((unsigned char *)pXVar45) + 0x20)) &&
             (*(ulong **)(((unsigned char *)pXVar45) + 0x48) == param_7)) goto LAB_004e86b8;
          lVar29 = lVar29 + -1;
          if ((lVar29 == 0) ||
             (bVar7 = pXVar45 == *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8),
             pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8), bVar7)) break);
        }
      }
      else {
        lVar29 = 0x1389;
        while ((unsigned char *)pXVar45 != ((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4818) {
          if ((*(long *)(((unsigned char *)pXVar38) + 0x20) == *(long *)(((unsigned char *)pXVar45) + 0x20)) &&
             (((ulong)uVar46 << 0x30 | (ulong)(uVar8 & 0xffff) << 0x20 | (uVar33 & 0xffff) << 0x10 |
              uVar20 & 0xffff) == *(ulong *)(((unsigned char *)pXVar45) + 0x40))) goto LAB_004e86b8;
          lVar29 = lVar29 + -1;
          if ((lVar29 == 0) ||
             (bVar7 = pXVar45 == *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8),
             pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8), bVar7)) break);
        }
      }
    }
    pXVar45 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xf4c20));
    if ((pXVar45 == pXVar2) && (*(XpTexClutMgr_Impl **)pXVar2 == pXVar2)) goto LAB_004e86c4;
    lVar29 = *(long *)pXVar45;
    plVar24 = (long *)(*(long **)(((unsigned char *)pXVar45) + 8));
    *(long **)(lVar29 + 8) = plVar24;
    *plVar24 = lVar29;
    *(XpTexClutMgr_Impl **)pXVar45 = pXVar45;
    *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 8) = pXVar45;
    puVar40 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0xf4c28));
    if (puVar40 == (ulong *)0x0) {
LAB_004e8f44:
      puVar23 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf4c20));
      bVar18 = 0;
      *(undefined8 **)(((unsigned char *)pXVar45) + 8) = puVar23;
      *puVar23 = (undefined8)(pXVar45);
      *(XpTexClutMgr_Impl **)pXVar45 = pXVar2;
      *(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xf4c20) = pXVar45;
      goto switchD_004e80a0_caseD_3;
    }
    *(ulong **)(((unsigned char *)pXVar45) + 0x48) = param_7;
    *(long *)(((unsigned char *)pXVar45) + 0x20) = *(long *)(((unsigned char *)pXVar38) + 0x20);
    uVar21 = *(uint *)(((unsigned char *)pXVar38) + 0x28) >> 8 & 0xf;
    *(uint *)(((unsigned char *)pXVar45) + 0x28) = *(uint *)(((unsigned char *)pXVar38) + 0x28);
    if (3 < uVar21) goto LAB_004e8f44;
    uVar14 = (uVar25 & 0xf) << 6;
    uVar5 = uVar14 | (uVar25 & 0x10) << 0xe;
    uVar30 = (ulong)uVar5;
    uVar32 = param_8 >> 3;
    uVar10 = (ulong)uVar32;
    switch(uVar21) {
    case 0:
      if (bVar3 == 0) {
        if (param_7 == (ulong *)0x0) {
          xplibgpu_ImageConvBpp4toBpp32
                    ((uint *)puVar40,(*(unsigned char **)&PTR_gTPage_00bbfda0) + uVar30 * 2,param_8,param_9,0x1000,
                     (uint *)(((unsigned char *)pXVar38) + 0x34));
        }
        else {
          xplibgpu_ImageConvBpp4toBpp32
                    ((uint *)puVar40,param_7,param_8,param_9,param_8,(uint *)(((unsigned char *)pXVar38) + 0x34));
        }
        break;
      }
      if (param_7 == (ulong *)0x0) {
        if (param_9 != 0) {
          uVar20 = 0;
          puVar1 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + uVar30 * 2;
          uVar33 = uVar10 & 0x1ffffffe;
          puVar27 = (ulong *)(puVar40);
          do {
            if (uVar32 != 0) {
              if (uVar32 == 1) {
LAB_004e8c44:
                uVar39 = 0;
              }
              else {
                lVar29 = uVar20 * (param_8 & 0xfffffff8);
                if (((ulong *)((long)puVar40 + lVar29) <
                     (*(unsigned char **)&PTR_gTPage_00bbfda0) + (uVar20 * 0x400 + (ulong)(uVar5 + uVar32 * 2)) * 2) &&
                   ((*(unsigned char **)&PTR_gTPage_00bbfda0) + (uVar20 * 0x400 + uVar30) * 2 <
                    (undefined *)((long)puVar40 + lVar29 + (ulong)(param_8 & 0xfffffff8))))
                goto LAB_004e8c44;
                lVar29 = 0;
                uVar39 = uVar33;
                puVar16 = (ulong *)(puVar27);
                do {
                  uVar41 = *(ulong *)(puVar1 + lVar29);
                  uVar39 = uVar39 - 2;
                  lVar29 = lVar29 + 8;
                  uVar55 = (uint7)CONCAT11((char)(uVar41 >> 0x18),
                                           (char)((uVar41 & 0xffffffff) >> 0x14)) & 0xf0f;
                  uVar56 = (uint7)CONCAT11((char)(uVar41 >> 0x38),(char)(uVar41 >> 0x34)) & 0xf0f;
                  uVar55 = (uint7)CONCAT12((char)(uVar55 >> 8),
                                           CONCAT11((char)uVar55,(char)(uVar41 >> 0x10))) & 0xffff0f
                  ;
                  uVar56 = (uint7)CONCAT12((char)(uVar56 >> 8),
                                           CONCAT11((char)uVar56,(char)(uVar41 >> 0x30))) & 0xffff0f
                  ;
                  uVar51 = (uint6)CONCAT12((char)(uVar55 >> 8),
                                           CONCAT11((char)uVar55,
                                                    (char)((uVar41 & 0xffffffff) >> 0xc))) &
                           0xffff0f;
                  uVar52 = (uint6)CONCAT12((char)(uVar56 >> 8),
                                           CONCAT11((char)uVar56,(char)(uVar41 >> 0x2c))) & 0xffff0f
                  ;
                  uVar57 = (decltype(uVar57))CONCAT12((char)(uVar41 >> 8),(ushort)(byte)uVar41) & 0xfff0f;
                  uVar58 = (decltype(uVar58))CONCAT12((char)(uVar41 >> 0x28),(ushort)(byte)(uVar41 >> 0x20)) & 0xfff0f
                  ;
                  puVar16[1] = CONCAT17((char)(((uVar41 >> 0x20) << 0x14) >> 0x30),
                                        CONCAT16((char)(uVar56 >> 0x10),
                                                 CONCAT15((char)(uVar52 >> 0x10),
                                                          CONCAT14((char)(uVar52 >> 8),
                                                                   CONCAT13((char)uVar52,
                                                                            CONCAT12((char)(uVar58 
                                                  >> 0x10),CONCAT11((char)(uVar41 >> 0x24),
                                                                    (char)uVar58))))))) &
                               0xffffffffffff0fff;
                  *puVar16 = CONCAT17((char)(((uVar41 & 0xffffffff) << 0x14) >> 0x30),
                                      CONCAT16((char)(uVar55 >> 0x10),
                                               CONCAT15((char)(uVar51 >> 0x10),
                                                        CONCAT14((char)(uVar51 >> 8),
                                                                 CONCAT13((char)uVar51,
                                                                          CONCAT12((char)(uVar57 >>
                                                                                         0x10),
                                                                                   CONCAT11((char)((
                                                  uVar41 & 0xffffffff) >> 4),(char)uVar57))))))) &
                             0xffffffffffff0fff;
                  puVar16 = (ulong *)(puVar16 + 2);
                } while (uVar39 != 0);
                uVar39 = uVar33;
                if (uVar33 == uVar10) goto LAB_004e8be8;
              }
              do {
                uVar21 = *(uint *)(puVar1 + uVar39 * 4);
                puVar27[uVar39] =
                     ((ulong)uVar21 & 0xf000000) << 0x18 | (ulong)(uVar21 >> 0x1c) << 0x38 |
                     ((ulong)(uVar21 >> 0x14) & 0xf) << 0x28 |
                     (ulong)uVar21 & 0xf | ((ulong)(uVar21 >> 0x10) & 0xf) << 0x20 |
                     (ulong)(uVar21 << 0xc) & 0xf000000 | (ulong)(uVar21 << 8) & 0xf0000 |
                     (ulong)(uVar21 << 4) & 0xf00;
                uVar39 = uVar39 + 1;
              } while (uVar10 != uVar39);
            }
LAB_004e8be8:
            uVar20 = uVar20 + 1;
            puVar1 = (undefined *)(puVar1 + 0x800);
            puVar27 = (ulong *)(puVar27 + uVar10);
          } while (uVar20 != param_9);
          XVar44 = (unsigned char)0x0;
          goto LAB_004e8e5c;
        }
      }
      else if (param_9 != 0) {
        uVar20 = 0;
        uVar33 = uVar10 & 0x1ffffffe;
        puVar16 = (ulong *)(puVar40);
        puVar27 = (ulong *)(param_7);
        do {
          if (uVar32 != 0) {
            if (uVar32 == 1) {
LAB_004e85dc:
              uVar39 = 0;
            }
            else {
              lVar42 = uVar20 * (uVar32 << 2);
              lVar29 = uVar20 * (param_8 & 0xfffffff8);
              uVar39 = uVar33;
              puVar13 = (ulong *)(puVar16);
              puVar15 = (ulong *)(puVar27);
              if (((ulong *)((long)puVar40 + lVar29) <
                   (ulong *)((long)param_7 + lVar42 + (ulong)(uVar32 << 2))) &&
                 ((ulong *)((long)param_7 + lVar42) <
                  (ulong *)((long)puVar40 + lVar29 + (ulong)(param_8 & 0xfffffff8))))
              goto LAB_004e85dc;
              do {
                uVar30 = *puVar15;
                uVar39 = uVar39 - 2;
                uVar55 = (uint7)CONCAT11((char)(uVar30 >> 0x18),
                                         (char)((uVar30 & 0xffffffff) >> 0x14)) & 0xf0f;
                uVar56 = (uint7)CONCAT11((char)(uVar30 >> 0x38),(char)(uVar30 >> 0x34)) & 0xf0f;
                uVar55 = (uint7)CONCAT12((char)(uVar55 >> 8),
                                         CONCAT11((char)uVar55,(char)(uVar30 >> 0x10))) & 0xffff0f;
                uVar56 = (uint7)CONCAT12((char)(uVar56 >> 8),
                                         CONCAT11((char)uVar56,(char)(uVar30 >> 0x30))) & 0xffff0f;
                uVar51 = (uint6)CONCAT12((char)(uVar55 >> 8),
                                         CONCAT11((char)uVar55,(char)((uVar30 & 0xffffffff) >> 0xc))
                                        ) & 0xffff0f;
                uVar52 = (uint6)CONCAT12((char)(uVar56 >> 8),
                                         CONCAT11((char)uVar56,(char)(uVar30 >> 0x2c))) & 0xffff0f;
                uVar57 = (decltype(uVar57))CONCAT12((char)(uVar30 >> 8),(ushort)(byte)uVar30) & 0xfff0f;
                uVar58 = (decltype(uVar58))CONCAT12((char)(uVar30 >> 0x28),(ushort)(byte)(uVar30 >> 0x20)) & 0xfff0f;
                puVar13[1] = CONCAT17((char)(((uVar30 >> 0x20) << 0x14) >> 0x30),
                                      CONCAT16((char)(uVar56 >> 0x10),
                                               CONCAT15((char)(uVar52 >> 0x10),
                                                        CONCAT14((char)(uVar52 >> 8),
                                                                 CONCAT13((char)uVar52,
                                                                          CONCAT12((char)(uVar58 >>
                                                                                         0x10),
                                                                                   CONCAT11((char)(
                                                  uVar30 >> 0x24),(char)uVar58))))))) &
                             0xffffffffffff0fff;
                *puVar13 = CONCAT17((char)(((uVar30 & 0xffffffff) << 0x14) >> 0x30),
                                    CONCAT16((char)(uVar55 >> 0x10),
                                             CONCAT15((char)(uVar51 >> 0x10),
                                                      CONCAT14((char)(uVar51 >> 8),
                                                               CONCAT13((char)uVar51,
                                                                        CONCAT12((char)(uVar57 >>
                                                                                       0x10),
                                                                                 CONCAT11((char)((
                                                  uVar30 & 0xffffffff) >> 4),(char)uVar57))))))) &
                           0xffffffffffff0fff;
                puVar13 = (ulong *)(puVar13 + 2);
                puVar15 = (ulong *)(puVar15 + 1);
              } while (uVar39 != 0);
              uVar39 = uVar33;
              if (uVar33 == uVar10) goto LAB_004e8574;
            }
            do {
              uVar21 = *(uint *)((long)puVar27 + uVar39 * 4);
              puVar16[uVar39] =
                   ((ulong)uVar21 & 0xf000000) << 0x18 | (ulong)(uVar21 >> 0x1c) << 0x38 |
                   ((ulong)(uVar21 >> 0x14) & 0xf) << 0x28 |
                   (ulong)uVar21 & 0xf | ((ulong)(uVar21 >> 0x10) & 0xf) << 0x20 |
                   (ulong)(uVar21 << 0xc) & 0xf000000 | (ulong)(uVar21 << 8) & 0xf0000 |
                   (ulong)(uVar21 << 4) & 0xf00;
              uVar39 = uVar39 + 1;
            } while (uVar10 != uVar39);
          }
LAB_004e8574:
          uVar20 = uVar20 + 1;
          puVar27 = (ulong *)((long)puVar27 + uVar10 * 4);
          puVar16 = (ulong *)(puVar16 + uVar10);
        } while (uVar20 != param_9);
      }
LAB_004e8b70:
      XVar44 = (unsigned char)0x0;
      goto LAB_004e8e5c;
    case 1:
      uVar20 = (ulong)param_9;
      lVar29 = uVar10 * 8;
      if (bVar3 != 0) {
        if (param_7 == (ulong *)0x0) {
          if (param_9 == 0) goto LAB_004e9038;
          puVar1 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + uVar30 * 2;
          puVar27 = (ulong *)(puVar40);
          do {
            if ((param_8 & 0xfffffff8) != 0) {
              memmove(puVar27,puVar1,(ulong)(param_8 & 0xfffffff8));
            }
            puVar1 = (undefined *)(puVar1 + 0x800);
            uVar20 = uVar20 - 1;
            puVar27 = (ulong *)(puVar27 + uVar10);
          } while (uVar20 != 0);
        }
        else {
          if (param_9 == 0) {
LAB_004e9038:
            XVar44 = (unsigned char)0x1;
            goto LAB_004e8e5c;
          }
          lVar42 = 0;
          do {
            if ((param_8 & 0xfffffff8) != 0) {
              memmove((void *)((long)puVar40 + lVar42),(void *)((long)param_7 + lVar42),
                      (ulong)(param_8 & 0xfffffff8));
            }
            uVar20 = uVar20 - 1;
            lVar42 = lVar42 + lVar29;
          } while (uVar20 != 0);
        }
        XVar44 = (unsigned char)0x1;
        goto LAB_004e8e5c;
      }
      if (param_7 == (ulong *)0x0) {
        if (param_9 != 0) {
          uVar10 = 0;
          XVar44 = (unsigned char)0x2;
          puVar1 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + uVar30 * 2;
          puVar27 = (ulong *)(puVar40);
          do {
            if (uVar32 != 0) {
              lVar42 = 0;
              do {
                uVar33 = *(ulong *)(puVar1 + lVar42);
                lVar42 = lVar42 + 8;
                *(undefined4 *)puVar27 = *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 & 0xff) * 4 + 0x34);
                *(undefined4 *)((long)puVar27 + 4) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 8 & 0xff) * 4 + 0x34);
                *(undefined4 *)(puVar27 + 1) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x10 & 0xff) * 4 + 0x34);
                *(undefined4 *)((long)puVar27 + 0xc) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x18 & 0xff) * 4 + 0x34);
                *(undefined4 *)(puVar27 + 2) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x20 & 0xff) * 4 + 0x34);
                *(undefined4 *)((long)puVar27 + 0x14) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x28 & 0xff) * 4 + 0x34);
                *(undefined4 *)(puVar27 + 3) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x30 & 0xff) * 4 + 0x34);
                *(undefined4 *)((long)puVar27 + 0x1c) =
                     *(undefined4 *)(((unsigned char *)pXVar38) + (uVar33 >> 0x36 & 0x3fc) + 0x34);
                puVar27 = (ulong *)(puVar27 + 4);
              } while (lVar29 != lVar42);
            }
            uVar10 = uVar10 + 1;
            puVar1 = (undefined *)(puVar1 + 0x800);
          } while (uVar10 != uVar20);
          goto LAB_004e8e5c;
        }
      }
      else if (param_9 != 0) {
        uVar33 = 0;
        puVar27 = (ulong *)(puVar40);
        do {
          if (uVar32 != 0) {
            lVar42 = 0;
            do {
              uVar39 = *(ulong *)((long)param_7 + lVar42);
              lVar42 = lVar42 + 8;
              *(undefined4 *)puVar27 = *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 & 0xff) * 4 + 0x34);
              *(undefined4 *)((long)puVar27 + 4) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 8 & 0xff) * 4 + 0x34);
              *(undefined4 *)(puVar27 + 1) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x10 & 0xff) * 4 + 0x34);
              *(undefined4 *)((long)puVar27 + 0xc) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x18 & 0xff) * 4 + 0x34);
              *(undefined4 *)(puVar27 + 2) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x20 & 0xff) * 4 + 0x34);
              *(undefined4 *)((long)puVar27 + 0x14) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x28 & 0xff) * 4 + 0x34);
              *(undefined4 *)(puVar27 + 3) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x30 & 0xff) * 4 + 0x34);
              *(undefined4 *)((long)puVar27 + 0x1c) =
                   *(undefined4 *)(((unsigned char *)pXVar38) + (uVar39 >> 0x36 & 0x3fc) + 0x34);
              puVar27 = (ulong *)(puVar27 + 4);
            } while (lVar29 != lVar42);
          }
          uVar33 = uVar33 + 1;
          param_7 = param_7 + uVar10;
        } while (uVar33 != uVar20);
      }
      break;
    case 2:
      if (param_7 == (ulong *)0x0) {
        local_70 = (undefined2)uVar14;
        local_6e = (undefined2)((uVar25 & 0x10) << 4);
        local_6c = 0x1000100;
        XpPs1VRam_storeImageBpp16ToBpp32((PS1_RECT *)&local_70,(uint *)puVar40);
      }
      else {
        puVar40 = (ulong *)(param_7);
      }
      break;
    case 3:
      uVar10 = (ulong)(-((uint)uVar33 >> 0xf & 1) & 0xfc000000 | ((uint)uVar33 & 0xffff) << 10);
      uVar5 = (uint)(short)uVar46;
      puVar1 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + (long)(short)uVar20 * 2 + uVar10 * 2;
      *(ulong *)(((unsigned char *)pXVar45) + 0x40) =
           (ulong)uVar46 << 0x30 | (ulong)(uVar8 & 0xffff) << 0x20 | (uVar33 & 0xffff) << 0x10 |
           uVar20 & 0xffff;
      uVar21 = param_8 >> 2;
      if (bVar3 != 0) {
        if (param_9 != 0) {
          local_a4 = 0;
          uVar33 = uVar39;
          if (uVar8 < 2) {
            uVar33 = 1;
          }
          lVar29 = uVar10 + (long)(short)uVar20;
          uVar32 = 0;
          uVar33 = uVar33 - 1;
          local_84 = 0;
          do {
            if (uVar21 != 0) {
              iVar9 = 0;
              uVar14 = 0;
              uVar17 = 1;
              iVar19 = -1;
              do {
                uVar28 = uVar17;
                if (uVar17 <= uVar21) {
                  uVar28 = uVar21;
                }
                uVar4 = iVar9 * uVar8;
                uVar10 = uVar33;
                if (uVar28 + iVar19 <= uVar33) {
                  uVar10 = (ulong)(uVar28 + iVar19);
                }
                uVar28 = uVar21;
                if (uVar21 < uVar4 + 1) {
                  uVar28 = uVar4 + 1;
                }
                uVar20 = uVar33;
                if (uVar28 + ~uVar4 <= uVar33) {
                  uVar20 = (ulong)(uVar28 + ~uVar4);
                }
                if (uVar46 != 0) {
                  uVar30 = uVar20 + 1;
                  lVar42 = 0;
                  uVar41 = uVar30 & 0x1fffffffc;
                  puVar26 = (undefined *)(puVar1);
                  uVar28 = local_84;
                  do {
                    uVar34 = (int)lVar42 + uVar32;
                    if (param_9 <= uVar34) break;
                    if (uVar8 != 0) {
                      puVar11 = (uint *)((long)puVar40 +
                                        (ulong)(uVar14 + (uVar34 * param_8 >> 2)) * 4);
                      if (uVar30 < 4) {
LAB_004e88f4:
                        uVar34 = 0;
                        uVar31 = 0;
                      }
                      else {
                        lVar35 = (ulong)(uVar4 + (uVar5 * param_8 * local_a4 + (int)lVar42 * param_8
                                                 >> 2)) * 4;
                        if (((undefined *)((long)puVar40 + lVar35) <
                             (*(unsigned char **)&PTR_gTPage_00bbfda0) + (lVar29 + 1 + uVar20 + lVar42 * 0x400) * 2) &&
                           ((*(unsigned char **)&PTR_gTPage_00bbfda0) + (lVar29 + lVar42 * 0x400) * 2 <
                            (undefined *)((long)puVar40 + lVar35 + uVar20 * 4 + 4)))
                        goto LAB_004e88f4;
                        lVar35 = 0;
                        puVar11 = (uint *)(puVar11 + uVar41);
                        lVar36 = (uVar10 + 1 >> 2 & 0x7fffffff) << 2;
                        puVar23 = (undefined8 *)
                                  ((long)puVar40 + (ulong)(uVar14 + (uVar28 >> 2)) * 4);
                        do {
                          uVar12 = *(undefined8 *)(puVar26 + lVar35);
                          lVar36 = lVar36 + -4;
                          lVar35 = lVar35 + 8;
                          uVar34 = (uint)(ulong)uVar12;
                          uVar47 = (ushort)((ulong)uVar12 >> 0x10);
                          uVar48 = (ushort)((ulong)uVar12 >> 0x20);
                          uVar49 = (ushort)((ulong)uVar12 >> 0x30);
                          uVar31 = (decltype(uVar31))CONCAT44((uint)(ulong)uVar47 << 8,(uVar34 & 0xffff) << 8) >> 0x10 &
                                   0xffffffffff0f;
                          uVar55 = (decltype(uVar55))CONCAT16((char)(uVar31 >> 0x20),(uint6)(uint3)(uVar31 << 0x10)) &
                                   0xfffffffffffff;
                          uVar31 = (decltype(uVar31))CONCAT44((uint)uVar49 << 8,(uint)uVar48 << 8) >> 0x10 &
                                   0xffffffffff0f;
                          uVar56 = (decltype(uVar56))CONCAT16((char)(uVar31 >> 0x20),(uint6)(uint3)(uVar31 << 0x10)) &
                                   0xfffffffffffff;
                          uVar31 = (ulong)(CONCAT24(uVar47,uVar34) & 0xffff0000ffff) &
                                   0xffffffffffffff0f;
                          uVar53 = (ulong)CONCAT14((char)(uVar31 >> 0x20),(uint)(byte)uVar31) &
                                   0xffffff0fffffffff;
                          uVar31 = (ulong)CONCAT51((int5)(((uint6)uVar49 << 0x20) >> 8),
                                                   (char)((ulong)uVar12 >> 0x20)) &
                                   0xffffffffffffff0f;
                          uVar54 = (ulong)CONCAT14((char)(uVar31 >> 0x20),(uint)(byte)uVar31) &
                                   0xffffff0fffffffff;
                          iVar50 = (uVar34 & 0xffff) << 4;
                          uVar31 = (ulong)CONCAT61((int6)(CONCAT44((uint)(ulong)uVar47 << 4,iVar50) >> 0x10
                                                         ),(char)((uint)iVar50 >> 8)) &
                                   0xffffffffffff0f;
                          uVar51 = (decltype(uVar51))CONCAT15((char)(uVar31 >> 0x20),(uint5)(ushort)(uVar31 << 8)) &
                                   0xfffffffffff;
                          uVar31 = (ulong)CONCAT61((int6)(CONCAT44((uint)uVar49 << 4,
                                                                   (uint)uVar48 << 4) >> 0x10),
                                                   (char)(((uint)uVar48 << 4) >> 8)) &
                                   0xffffffffffff0f;
                          uVar52 = (decltype(uVar52))CONCAT15((char)(uVar31 >> 0x20),(uint5)(ushort)(uVar31 << 8)) &
                                   0xfffffffffff;
                          puVar23[1] = CONCAT17((char)(((uint)uVar49 << 0xc) >> 0x18),
                                                CONCAT16((char)(uVar56 >> 0x30),
                                                         CONCAT15((char)(uVar52 >> 0x28),
                                                                  CONCAT14((char)(uVar54 >> 0x20),
                                                                           CONCAT13((char)(((uint)
                                                  uVar48 << 0xc) >> 0x18),
                                                  CONCAT12((char)(uVar56 >> 0x10),
                                                           CONCAT11((char)(uVar52 >> 8),(char)uVar54
                                                                   )))))));
                          *puVar23 = CONCAT17((char)(((uint)(ulong)uVar47 << 0xc) >> 0x18),
                                              CONCAT16((char)(uVar55 >> 0x30),
                                                       CONCAT15((char)(uVar51 >> 0x28),
                                                                CONCAT14((char)(uVar53 >> 0x20),
                                                                         CONCAT13((char)(((uVar34 & 
                                                  0xffff) << 0xc) >> 0x18),
                                                  CONCAT12((char)(uVar55 >> 0x10),
                                                           CONCAT11((char)(uVar51 >> 8),(char)uVar53
                                                                   )))))));
                          puVar23 = (undefined8 *)(puVar23 + 2);
                        } while (lVar36 != 0);
                        uVar34 = (uint)uVar30 & 0xfffffffc;
                        uVar31 = uVar41;
                        if (uVar30 == uVar41) goto LAB_004e8878;
                      }
                      uVar34 = uVar17 + uVar34;
                      do {
                        uVar47 = *(ushort *)(puVar26 + uVar31 * 2);
                        uVar31 = uVar31 + 1;
                        *puVar11 = (uVar47 & 0xf00) << 8 | (uint)(uVar47 >> 0xc) << 0x18 |
                                   uVar47 & 0xf | (uVar47 >> 4 & 0xf) << 8;
                        if (uVar39 <= uVar31) break;
                        bVar7 = uVar34 < uVar21;
                        uVar34 = uVar34 + 1;
                        puVar11 = (uint *)(puVar11 + 1);
                      } while (bVar7);
                    }
LAB_004e8878:
                    lVar42 = lVar42 + 1;
                    puVar26 = (undefined *)(puVar26 + 0x800);
                    uVar28 = uVar28 + param_8;
                  } while ((uint)lVar42 < uVar5);
                }
                uVar14 = uVar14 + uVar8;
                iVar9 = iVar9 + 1;
                uVar17 = uVar17 + uVar8;
                iVar19 = iVar19 - uVar8;
              } while (uVar14 < uVar21);
            }
            uVar32 = uVar32 + uVar5;
            local_a4 = local_a4 + 1;
            local_84 = local_84 + uVar5 * param_8;
          } while (uVar32 < param_9);
        }
        goto LAB_004e8b70;
      }
      if (param_9 != 0) {
        uVar32 = 0;
        do {
          if (uVar21 != 0) {
            uVar14 = 0;
            lVar29 = 1;
            do {
              if (uVar46 != 0) {
                uVar10 = 0;
                puVar26 = (undefined *)(puVar1);
                do {
                  uVar17 = uVar32 + (int)uVar10;
                  if (param_9 <= uVar17) break;
                  if (uVar8 != 0) {
                    puVar37 = (undefined4 *)
                              ((long)puVar40 + (ulong)(uVar14 * 4 + uVar17 * param_8) * 4);
                    uVar20 = 0;
                    do {
                      uVar47 = *(ushort *)(puVar26 + uVar20 * 2);
                      *puVar37 = *(undefined4 *)(((unsigned char *)pXVar38) + ((ulong)uVar47 & 0xf) * 4 + 0x34);
                      puVar37[1] = *(undefined4 *)
                                    (((unsigned char *)pXVar38) + ((ulong)(uVar47 >> 4) & 0xf) * 4 + 0x34);
                      puVar37[2] = *(undefined4 *)
                                    (((unsigned char *)pXVar38) + ((ulong)(uVar47 >> 8) & 0xf) * 4 + 0x34);
                      puVar37[3] = *(undefined4 *)(((unsigned char *)pXVar38) + ((ulong)(uVar47 >> 10) & 0x3c) + 0x34);
                      if (uVar39 <= uVar20 + 1) break;
                      iVar9 = (int)uVar20;
                      puVar37 = (undefined4 *)(puVar37 + 4);
                      uVar20 = uVar20 + 1;
                    } while ((uint)((int)lVar29 + iVar9) < uVar21);
                  }
                  uVar10 = uVar10 + 1;
                  puVar26 = (undefined *)(puVar26 + 0x800);
                } while (uVar10 < uVar5);
              }
              uVar14 = uVar14 + uVar8;
              lVar29 = lVar29 + uVar39;
            } while (uVar14 < uVar21);
          }
          uVar32 = uVar32 + uVar5;
        } while (uVar32 < param_9);
      }
    }
    XVar44 = (unsigned char)0x2;
LAB_004e8e5c:
    glPixelStorei(0xcf5,1);
    glGetError();
    pXVar43 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar45) + 0x2c);
    if (*(int *)pXVar43 == 0) {
LAB_004e8f0c:
      *(uint *)(((unsigned char *)pXVar45) + 0x30) = param_8;
      *(uint *)(((unsigned char *)pXVar45) + 0x34) = param_9;
      ((unsigned char *)pXVar45)[0x38] = XVar44;
      glActiveTexture(0x84c0);
      glGetError();
      glGenTextures(1,pXVar43);
      if ((*(int *)(((unsigned char *)pXVar45) + 0x2c) == 0) || (iVar9 = glGetError(), iVar9 != 0)) {
        *(int *)pXVar43 = 0;
        goto LAB_004e8f44;
      }
      glBindTexture(0xde1,*(int *)pXVar43);
      glGetError();
      if (1 < (byte)XVar44) {
        glTexImage2D(0xde1,0,0x1908,param_8,param_9,0,0x1908,0x1401,puVar40);
        goto LAB_004e9068;
      }
      if (bVar18 == 0) {
        glTexImage2D(0xde1,0,0x1906,param_8,param_9,0,0x1906,0x1401,puVar40);
        goto LAB_004e90d0;
      }
      glTexImage2D(0xde1,0,0x1909,param_8,param_9,0,0x1909,0x1401,puVar40);
      glGetError();
    }
    else {
      if (((*(uint *)(((unsigned char *)pXVar45) + 0x30) != param_8) || (*(uint *)(((unsigned char *)pXVar45) + 0x34) != param_9)) ||
         (XVar44 != ((unsigned char *)pXVar45)[0x38])) {
        glDeleteTextures(1,pXVar43);
        glGetError();
        *(int *)pXVar43 = 0;
        goto LAB_004e8f0c;
      }
      glActiveTexture(0x84c0);
      glGetError();
      glBindTexture(0xde1,*(int *)pXVar43);
      glGetError();
      if ((byte)XVar44 < 2) {
        if (bVar18 == 0) {
          glTexSubImage2D(0xde1,0,0,0,param_8,param_9,0x1906,0x1401,puVar40);
LAB_004e90d0:
          glGetError();
          FUN_004e9fe4((long)(pXVar38));
        }
        else {
          glTexSubImage2D(0xde1,0,0,0,param_8,param_9,0x1909,0x1401,puVar40);
          glGetError();
        }
      }
      else {
        glTexSubImage2D(0xde1,0,0,0,param_8,param_9,0x1908,0x1401,puVar40);
LAB_004e9068:
        glGetError();
        plVar24 = (long *)(*(long **)(((unsigned char *)pXVar38) + 0x18));
        *(long **)(((unsigned char *)pXVar45) + 0x18) = plVar24;
        *plVar24 = (long)(((unsigned char *)pXVar45) + 0x10);
        *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar45) + 0x10) = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar38) + 0x10);
        *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar38) + 0x18) = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar45) + 0x10);
      }
    }
    puVar23 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4820));
    *(undefined8 **)(((unsigned char *)pXVar45) + 8) = puVar23;
    *puVar23 = (undefined8)(pXVar45);
    *(XpTexClutMgr_Impl **)pXVar45 = ((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4818;
    *(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)uVar25 * 0x10 + 0xf4820) = pXVar45;
    bVar7 = true;
    iVar9 = *(int *)(((unsigned char *)pXVar45) + 0x2c);
    goto joined_r0x004e86c0;
  }
  goto LAB_004e86c4;
LAB_004e86b8:
  bVar7 = false;
  iVar9 = *(int *)(((unsigned char *)pXVar45) + 0x2c);
joined_r0x004e86c0:
  if (iVar9 != 0) {
    XVar44 = (unsigned char)0x3;
    if (bVar18 == 0) {
      XVar44 = ((unsigned char *)pXVar45)[0x38];
    }
    lVar29 = 0x1c;
    if (1 < (byte)XVar44) {
      lVar29 = 0x20;
    }
    iVar19 = *(int *)(((unsigned char *)pXVar2) + lVar29);
    if (bVar7) {
LAB_004e9194:
      if ((byte)XVar44 < 2) {
        if (*(int *)(((unsigned char *)pXVar38) + 0x30) == 0) {
          FUN_004e9fe4((long)(pXVar38));
        }
        glActiveTexture(0x84c1);
        glGetError();
        glBindTexture(0xde1,*(undefined4 *)(((unsigned char *)pXVar38) + 0x30));
        glGetError();
        glActiveTexture(0x84c0);
        glGetError();
        glBindTexture(0xde1,iVar9);
        glGetError();
        glUseProgram(*(undefined4 *)(((unsigned char *)self) + 0xf4c34));
        glGetError();
        glUniform1i(*(undefined4 *)(((unsigned char *)self) + 0xf4c4c),0);
        glGetError();
        pXVar45 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xf4c50);
        uVar12 = 1;
      }
      else {
        glUseProgram(*(undefined4 *)(((unsigned char *)self) + 0xf4c38));
        glGetError();
        uVar12 = 0;
        pXVar45 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xf4c54);
      }
      glUniform1i(*(undefined4 *)pXVar45,uVar12);
      glGetError();
      glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c3c));
      glGetError();
      glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c40));
      glGetError();
      glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c44));
      glGetError();
      *(int *)(((unsigned char *)self) + 0xf4cb0) = iVar19;
      *(int *)(((unsigned char *)self) + 0xf4cb4) = iVar9;
      *(long *)(((unsigned char *)self) + 0xf4cb8) = *(long *)(((unsigned char *)pXVar38) + 0x20);
    }
    else if (((*(int *)(((unsigned char *)self) + 0xf4cb4) != iVar9) || (*(int *)(((unsigned char *)self) + 0xf4cb0) != iVar19)) ||
            (((byte)XVar44 < 2 && (*(long *)(((unsigned char *)self) + 0xf4cb8) != *(long *)(((unsigned char *)pXVar38) + 0x20))))) {
      glActiveTexture(0x84c0);
      glGetError();
      glBindTexture(0xde1,iVar9);
      glGetError();
      goto LAB_004e9194;
    }
    uVar22 = 0x2600;
    if (((unsigned char *)self)[0xf4ccc] != (unsigned char)0x0 && 1 < (byte)XVar44) {
      uVar22 = 0x2601;
    }
    glTexParameteri(0xde1,0x2801,uVar22);
    glGetError();
    glTexParameteri(0xde1,0x2800,uVar22);
    glGetError();
    uVar22 = 0x812f;
    if (((unsigned char *)self)[0xf4ccd] != (unsigned char)0x0) {
      uVar22 = 0x2901;
    }
    glTexParameteri(0xde1,0x2802,uVar22);
    glGetError();
    glTexParameteri(0xde1,0x2803,uVar22);
    glGetError();
    bVar18 = (byte)((unsigned char *)pXVar38)[0x2c] & 1;
    goto switchD_004e80a0_caseD_3;
  }
LAB_004e86c4:
  bVar18 = 0;
switchD_004e80a0_caseD_3:
  if (*(long *)(lVar6 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar18;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_setTexClut(0x3e8018UL, (void *)static_cast<byte (*)(XpTexClutMgr_Impl *, long, uint, uint, uint, long, ulong *, uint, uint)>(&XpTexClutMgr_Impl_setTexClut));
