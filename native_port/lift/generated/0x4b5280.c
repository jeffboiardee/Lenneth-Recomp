#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// update @ 0x4b5280

/* ScrollModule_update() */

void __thiscall ScrollModule_update(ScrollModule *self)

{
  undefined *puVar1;
  bool bVar2;
  uint uVar3;
  ulong uVar4;
  undefined2 *puVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  long lVar12;
  uint uVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  puVar5 = (undefined2 *)(*(undefined2 **)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8));
  if (puVar5 == (undefined2 *)0x0) {
    puVar5 = (undefined2 *)(lift_new(0x74));
    *puVar5 = 0;
    *(undefined1 *)(puVar5 + 1) = 0;
    *(undefined1 *)(puVar5 + 0x38) = 0;
    *(undefined8 *)(puVar5 + 2) = 0;
    *(undefined8 *)((long)puVar5 + 9) = 0;
    *(undefined8 *)(puVar5 + 0xe) = 0;
    *(undefined8 *)(puVar5 + 10) = 0;
    *(undefined8 *)(puVar5 + 0x16) = 0;
    *(undefined8 *)(puVar5 + 0x12) = 0;
    *(undefined8 *)(puVar5 + 0x1e) = 0;
    *(undefined8 *)(puVar5 + 0x1a) = 0;
    *(undefined8 *)((long)puVar5 + 0x47) = 0;
    *(undefined8 *)((long)puVar5 + 0x3f) = 0;
    *(undefined8 *)(puVar5 + 0x2c) = 0;
    *(undefined8 *)(puVar5 + 0x28) = 0;
    *(undefined8 *)(puVar5 + 0x34) = 0;
    *(undefined8 *)(puVar5 + 0x30) = 0;
    *(undefined2 **)puVar1 = puVar5;
  }
  fVar17 = (float)*(int *)(puVar5 + 4);
  fVar18 = 719.0 - (float)*(int *)(puVar5 + 6);
  *(undefined4 *)(((unsigned char *)self) + 0xd8) = 0;
  if (((*(float *)(((unsigned char *)self) + 0xe4) == -9999.0) || (((unsigned char *)self)[0xfd] != (unsigned char)0x0)) &&
     (*(long *)(((unsigned char *)self) + 0x20) != 0)) {
    uVar4 = (decltype(uVar4))CCursor_IsPush(-1);
    if ((uVar4 & 1) == 0) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0xfd) = 0x0;
      goto LAB_004b5400;
    }
    uVar4 = (decltype(uVar4))ScrollModule_checkScrollBarTouch(self,fVar17,fVar18 - *(float *)(((unsigned char *)self) + 0xd8));
    if (((uVar4 & 1) == 0) && (((unsigned char *)self)[0xfd] == (unsigned char)0x0)) goto LAB_004b5400;
    fVar16 = fVar18 - *(float *)(((unsigned char *)self) + 0xd8);
    fVar15 = *(float *)(((unsigned char *)self) + 200) * 0.9 * 0.5;
    fVar14 = *(float *)(((unsigned char *)self) + 0xc0) + fVar15;
    fVar15 = *(float *)(((unsigned char *)self) + 0xc0) - fVar15;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xfd) = 0x1;
    fVar17 = fVar14;
    if ((fVar16 <= fVar14) && (fVar17 = fVar16, fVar16 < fVar15)) {
      fVar17 = fVar15;
    }
    fVar17 = *(float *)(((unsigned char *)self) + 0xac) * (1.0 - (fVar17 - fVar15) / (fVar14 - fVar15));
    fVar14 = fVar17 - *(float *)(((unsigned char *)self) + 0xa8);
    if ((fVar18 != 0.0) && (10.0 < ABS(fVar17 - *(float *)(((unsigned char *)self) + 0xa8)))) {
      if (((unsigned char *)self)[0x102] == (unsigned char)0x0) {
        lVar7 = *(long *)(((unsigned char *)self) + 0x48);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x102) = 0x1;
        if (*(long *)(((unsigned char *)self) + 0x50) != lVar7) {
          uVar4 = 0;
          uVar10 = 1;
          do {
            *(undefined1 *)(*(long *)(lVar7 + uVar4 * 8) + 0x11) = 1;
            lVar7 = *(long *)(((unsigned char *)self) + 0x48);
            bVar2 = uVar10 < (ulong)(*(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3);
            uVar4 = uVar10;
            uVar10 = (ulong)((int)uVar10 + 1);
          } while (bVar2);
        }
        lVar7 = *(long *)(((unsigned char *)self) + 0xa0);
        if ((lVar7 != 0) && (lVar9 = *(long *)(lVar7 + 8), *(long *)(lVar7 + 0x10) != lVar9)) {
          uVar4 = 0;
          uVar10 = 1;
          do {
            *(undefined1 *)(*(long *)(lVar9 + uVar4 * 8) + 0x11) = 1;
            lVar9 = *(long *)(lVar7 + 8);
            bVar2 = uVar10 < (ulong)(*(long *)(lVar7 + 0x10) - lVar9 >> 3);
            uVar4 = uVar10;
            uVar10 = (ulong)((int)uVar10 + 1);
          } while (bVar2);
        }
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0xff) = 0x1;
    }
LAB_004b5650:
    fVar17 = *(float *)(((unsigned char *)self) + 0xb8);
    if (fVar17 == 0.0) goto LAB_004b58cc;
  }
  else {
LAB_004b5400:
    if ((fVar17 < *(float *)(((unsigned char *)self) + 0xbc) - *(float *)(((unsigned char *)self) + 0xc4) * 0.5) ||
       (*(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5 < fVar17)) {
LAB_004b5454:
      fVar17 = *(float *)(((unsigned char *)self) + 0xe4);
      uVar3 = 0;
      uVar13 = 0;
      if (fVar17 != -9999.0) goto LAB_004b5470;
      fVar14 = 0.0;
      lVar7 = *(long *)puVar1;
    }
    else {
      if ((fVar18 < *(float *)(((unsigned char *)self) + 0xd8) +
                    (*(float *)(((unsigned char *)self) + 0xc0) - *(float *)(((unsigned char *)self) + 200) * 0.5)) ||
         (*(float *)(((unsigned char *)self) + 0xd8) + *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * 0.5 < fVar18)
         ) goto LAB_004b5454;
      fVar17 = *(float *)(((unsigned char *)self) + 0xe4);
      uVar3 = 1;
LAB_004b5470:
      if (fVar17 == -9999.0) {
        *(float *)(((unsigned char *)self) + 0xe4) = fVar18;
        *(float *)(((unsigned char *)self) + 0xb0) = fVar18;
        fVar14 = 0.0;
      }
      else {
        fVar14 = *(float *)(((unsigned char *)self) + 0xb4);
        *(undefined4 *)(((unsigned char *)self) + 0xb8) = 0;
        if (fVar14 == 0.0) {
          *(float *)(((unsigned char *)self) + 0xb0) = fVar18 + -0.1;
          *(float *)(((unsigned char *)self) + 0xb4) = fVar18;
        }
        else if (fVar14 != fVar18) {
          *(float *)(((unsigned char *)self) + 0xb0) = fVar14;
          *(float *)(((unsigned char *)self) + 0xb4) = fVar18;
          *(unsigned char *)((char *)((unsigned char *)self) + 0x101) = 0x1;
        }
        if ((fVar18 != 0.0) && (10.0 < ABS(fVar18 - fVar17))) {
          if (((unsigned char *)self)[0x102] == (unsigned char)0x0) {
            lVar7 = *(long *)(((unsigned char *)self) + 0x48);
            *(unsigned char *)((char *)((unsigned char *)self) + 0x102) = 0x1;
            if (*(long *)(((unsigned char *)self) + 0x50) != lVar7) {
              uVar4 = 0;
              uVar10 = 1;
              do {
                *(undefined1 *)(*(long *)(lVar7 + uVar4 * 8) + 0x11) = 1;
                lVar7 = *(long *)(((unsigned char *)self) + 0x48);
                bVar2 = uVar10 < (ulong)(*(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3);
                uVar4 = uVar10;
                uVar10 = (ulong)((int)uVar10 + 1);
              } while (bVar2);
            }
            lVar7 = *(long *)(((unsigned char *)self) + 0xa0);
            if ((lVar7 != 0) && (lVar9 = *(long *)(lVar7 + 8), *(long *)(lVar7 + 0x10) != lVar9)) {
              uVar4 = 0;
              uVar10 = 1;
              do {
                *(undefined1 *)(*(long *)(lVar9 + uVar4 * 8) + 0x11) = 1;
                lVar9 = *(long *)(lVar7 + 8);
                bVar2 = uVar10 < (ulong)(*(long *)(lVar7 + 0x10) - lVar9 >> 3);
                uVar4 = uVar10;
                uVar10 = (ulong)((int)uVar10 + 1);
              } while (bVar2);
            }
          }
          *(unsigned char *)((char *)((unsigned char *)self) + 0xff) = 0x1;
        }
        *(float *)(((unsigned char *)self) + 0xe4) = fVar18;
        fVar14 = 0.0;
        if (((unsigned char *)self)[0x102] != (unsigned char)0x0) {
          fVar14 = fVar18 - fVar17;
        }
      }
      if (uVar3 == 0) {
        if (*(long *)puVar1 == 0) {
          puVar5 = (undefined2 *)(lift_new(0x74));
          *puVar5 = 0;
          *(undefined1 *)(puVar5 + 1) = 0;
          *(undefined1 *)(puVar5 + 0x38) = 0;
          *(undefined8 *)(puVar5 + 2) = 0;
          *(undefined8 *)((long)puVar5 + 9) = 0;
          *(undefined8 *)(puVar5 + 0xe) = 0;
          *(undefined8 *)(puVar5 + 10) = 0;
          *(undefined8 *)(puVar5 + 0x16) = 0;
          *(undefined8 *)(puVar5 + 0x12) = 0;
          *(undefined8 *)(puVar5 + 0x1e) = 0;
          *(undefined8 *)(puVar5 + 0x1a) = 0;
          *(undefined8 *)((long)puVar5 + 0x47) = 0;
          *(undefined8 *)((long)puVar5 + 0x3f) = 0;
          *(undefined8 *)(puVar5 + 0x2c) = 0;
          *(undefined8 *)(puVar5 + 0x28) = 0;
          *(undefined8 *)(puVar5 + 0x34) = 0;
          *(undefined8 *)(puVar5 + 0x30) = 0;
          *(undefined2 **)puVar1 = puVar5;
        }
        uVar4 = (decltype(uVar4))CCursor_IsPush(-1);
        if (((uVar4 & 1) == 0) || (((unsigned char *)self)[0x100] != (unsigned char)0x0)) goto LAB_004b55f0;
        lVar7 = *(long *)(((unsigned char *)self) + 0x48);
        if (*(long *)(((unsigned char *)self) + 0x50) != lVar7) {
          uVar4 = 1;
          uVar10 = 0;
          do {
            uVar8 = uVar4;
            *(undefined1 *)(*(long *)(lVar7 + uVar10 * 8) + 0x11) = 1;
            lVar7 = *(long *)(((unsigned char *)self) + 0x48);
            uVar11 = *(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3;
            if (uVar11 <= uVar10) goto LAB_004b5ac0;
            lVar9 = *(long *)(lVar7 + uVar10 * 8);
            if (*(char *)(lVar9 + 5) != '\0') {
              *(undefined1 *)(lVar9 + 6) = 0;
              lVar7 = *(long *)(((unsigned char *)self) + 0x48);
              uVar11 = *(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3;
            }
            uVar4 = (ulong)((int)uVar8 + 1);
            uVar10 = uVar8;
          } while (uVar8 < uVar11);
        }
        lVar7 = *(long *)(((unsigned char *)self) + 0xa0);
        if ((lVar7 != 0) && (lVar9 = *(long *)(lVar7 + 8), *(long *)(lVar7 + 0x10) != lVar9)) {
          uVar4 = 0;
          uVar10 = 1;
          do {
            *(undefined1 *)(*(long *)(lVar9 + uVar4 * 8) + 0x11) = 1;
            lVar9 = *(long *)(lVar7 + 8);
            bVar2 = uVar10 < (ulong)(*(long *)(lVar7 + 0x10) - lVar9 >> 3);
            uVar4 = uVar10;
            uVar10 = (ulong)((int)uVar10 + 1);
          } while (bVar2);
          lVar6 = *(long *)(((unsigned char *)self) + 0xa0);
          lVar7 = *(long *)(lVar6 + 8);
          lVar9 = *(long *)(lVar6 + 0x10);
          if (lVar9 != lVar7) {
            uVar4 = 1;
            uVar10 = 0;
            do {
              uVar8 = uVar4;
              lVar12 = *(long *)(lVar7 + uVar10 * 8);
              if (*(char *)(lVar12 + 5) != '\0') {
                *(undefined1 *)(lVar12 + 6) = 0;
                lVar7 = *(long *)(lVar6 + 8);
                lVar9 = *(long *)(lVar6 + 0x10);
              }
              uVar4 = (ulong)((int)uVar8 + 1);
              uVar10 = uVar8;
            } while (uVar8 < (ulong)(lVar9 - lVar7 >> 3));
          }
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x1;
        lVar7 = *(long *)puVar1;
      }
      else {
LAB_004b55f0:
        lVar7 = *(long *)puVar1;
      }
      uVar3 = 1;
      uVar13 = 1;
    }
    if (lVar7 == 0) {
      puVar5 = (undefined2 *)(lift_new(0x74));
      *puVar5 = 0;
      *(undefined1 *)(puVar5 + 1) = 0;
      *(undefined1 *)(puVar5 + 0x38) = 0;
      *(undefined8 *)(puVar5 + 2) = 0;
      *(undefined8 *)((long)puVar5 + 9) = 0;
      *(undefined8 *)(puVar5 + 0xe) = 0;
      *(undefined8 *)(puVar5 + 10) = 0;
      *(undefined8 *)(puVar5 + 0x16) = 0;
      *(undefined8 *)(puVar5 + 0x12) = 0;
      *(undefined8 *)(puVar5 + 0x1e) = 0;
      *(undefined8 *)(puVar5 + 0x1a) = 0;
      *(undefined8 *)((long)puVar5 + 0x47) = 0;
      *(undefined8 *)((long)puVar5 + 0x3f) = 0;
      *(undefined8 *)(puVar5 + 0x2c) = 0;
      *(undefined8 *)(puVar5 + 0x28) = 0;
      *(undefined8 *)(puVar5 + 0x34) = 0;
      *(undefined8 *)(puVar5 + 0x30) = 0;
      *(undefined2 **)puVar1 = puVar5;
      uVar13 = uVar3;
    }
    uVar3 = (decltype(uVar3))CCursor_IsPush(-1);
    if ((uVar3 & 1) == 0) {
      fVar14 = 0.0;
    }
    if ((uVar13 & uVar3) != 0) goto LAB_004b5650;
    if (*(long *)puVar1 == 0) {
      puVar5 = (undefined2 *)(lift_new(0x74));
      *puVar5 = 0;
      *(undefined1 *)(puVar5 + 1) = 0;
      *(undefined1 *)(puVar5 + 0x38) = 0;
      *(undefined8 *)(puVar5 + 2) = 0;
      *(undefined8 *)((long)puVar5 + 9) = 0;
      *(undefined8 *)(puVar5 + 0xe) = 0;
      *(undefined8 *)(puVar5 + 10) = 0;
      *(undefined8 *)(puVar5 + 0x16) = 0;
      *(undefined8 *)(puVar5 + 0x12) = 0;
      *(undefined8 *)(puVar5 + 0x1e) = 0;
      *(undefined8 *)(puVar5 + 0x1a) = 0;
      *(undefined8 *)((long)puVar5 + 0x47) = 0;
      *(undefined8 *)((long)puVar5 + 0x3f) = 0;
      *(undefined8 *)(puVar5 + 0x2c) = 0;
      *(undefined8 *)(puVar5 + 0x28) = 0;
      *(undefined8 *)(puVar5 + 0x34) = 0;
      *(undefined8 *)(puVar5 + 0x30) = 0;
      *(undefined2 **)puVar1 = puVar5;
    }
    uVar4 = (decltype(uVar4))CCursor_IsPush(-1);
    if ((uVar4 & 1) == 0) {
      if (((unsigned char *)self)[0x100] != (unsigned char)0x0) {
        lVar7 = *(long *)(((unsigned char *)self) + 0x48);
        lVar9 = *(long *)(((unsigned char *)self) + 0x50);
        if (lVar9 != lVar7) {
          uVar4 = 1;
          uVar10 = 0;
          do {
            uVar8 = uVar4;
            lVar6 = *(long *)(lVar7 + uVar10 * 8);
            if (*(char *)(lVar6 + 5) != '\0') {
              *(undefined1 *)(lVar6 + 6) = 1;
              lVar7 = *(long *)(((unsigned char *)self) + 0x48);
              lVar9 = *(long *)(((unsigned char *)self) + 0x50);
            }
            uVar4 = (ulong)((int)uVar8 + 1);
            uVar10 = uVar8;
          } while (uVar8 < (ulong)(lVar9 - lVar7 >> 3));
        }
        lVar7 = *(long *)(((unsigned char *)self) + 0xa0);
        if (lVar7 != 0) {
          lVar9 = *(long *)(lVar7 + 8);
          lVar6 = *(long *)(lVar7 + 0x10);
          if (lVar6 != lVar9) {
            uVar4 = 1;
            uVar10 = 0;
            do {
              uVar8 = uVar4;
              lVar12 = *(long *)(lVar9 + uVar10 * 8);
              if (*(char *)(lVar12 + 5) != '\0') {
                *(undefined1 *)(lVar12 + 6) = 1;
                lVar9 = *(long *)(lVar7 + 8);
                lVar6 = *(long *)(lVar7 + 0x10);
              }
              uVar4 = (ulong)((int)uVar8 + 1);
              uVar10 = uVar8;
            } while (uVar8 < (ulong)(lVar6 - lVar9 >> 3));
          }
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x0;
      }
    }
    else if (((unsigned char *)self)[0x100] == (unsigned char)0x0) {
      lVar7 = *(long *)(((unsigned char *)self) + 0x48);
      if (*(long *)(((unsigned char *)self) + 0x50) != lVar7) {
        uVar4 = 1;
        uVar10 = 0;
        do {
          uVar8 = uVar4;
          *(undefined1 *)(*(long *)(lVar7 + uVar10 * 8) + 0x11) = 1;
          lVar7 = *(long *)(((unsigned char *)self) + 0x48);
          uVar11 = *(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3;
          if (uVar11 <= uVar10) {
LAB_004b5ac0:
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          lVar9 = *(long *)(lVar7 + uVar10 * 8);
          if (*(char *)(lVar9 + 5) != '\0') {
            *(undefined1 *)(lVar9 + 6) = 0;
            lVar7 = *(long *)(((unsigned char *)self) + 0x48);
            uVar11 = *(long *)(((unsigned char *)self) + 0x50) - lVar7 >> 3;
          }
          uVar4 = (ulong)((int)uVar8 + 1);
          uVar10 = uVar8;
        } while (uVar8 < uVar11);
      }
      lVar7 = *(long *)(((unsigned char *)self) + 0xa0);
      if ((lVar7 != 0) && (lVar9 = *(long *)(lVar7 + 8), *(long *)(lVar7 + 0x10) != lVar9)) {
        uVar4 = 0;
        uVar10 = 1;
        do {
          *(undefined1 *)(*(long *)(lVar9 + uVar4 * 8) + 0x11) = 1;
          lVar9 = *(long *)(lVar7 + 8);
          bVar2 = uVar10 < (ulong)(*(long *)(lVar7 + 0x10) - lVar9 >> 3);
          uVar4 = uVar10;
          uVar10 = (ulong)((int)uVar10 + 1);
        } while (bVar2);
        lVar6 = *(long *)(((unsigned char *)self) + 0xa0);
        lVar7 = *(long *)(lVar6 + 8);
        lVar9 = *(long *)(lVar6 + 0x10);
        if (lVar9 != lVar7) {
          uVar4 = 1;
          uVar10 = 0;
          do {
            uVar8 = uVar4;
            lVar12 = *(long *)(lVar7 + uVar10 * 8);
            if (*(char *)(lVar12 + 5) != '\0') {
              *(undefined1 *)(lVar12 + 6) = 0;
              lVar7 = *(long *)(lVar6 + 8);
              lVar9 = *(long *)(lVar6 + 0x10);
            }
            uVar4 = (ulong)((int)uVar8 + 1);
            uVar10 = uVar8;
          } while (uVar8 < (ulong)(lVar9 - lVar7 >> 3));
        }
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x1;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0xff) = 0x0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x102) = 0x0;
    *(undefined4 *)(((unsigned char *)self) + 0xe4) = 0xc61c3c00;
    if (((unsigned char *)self)[0x101] == (unsigned char)0x0) {
      fVar17 = *(float *)(((unsigned char *)self) + 0xb8);
      *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
    }
    else {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x101) = 0x0;
      fVar17 = (*(float *)(((unsigned char *)self) + 0xb0) - *(float *)(((unsigned char *)self) + 0xb4)) +
               (*(float *)(((unsigned char *)self) + 0xb0) - *(float *)(((unsigned char *)self) + 0xb4));
      *(float *)(((unsigned char *)self) + 0xb8) = fVar17;
    }
    if (fVar17 == 0.0) {
      return;
    }
  }
  fVar17 = fVar17 + (0.0 - fVar17) / 10.0;
  fVar14 = -fVar17;
  *(float *)(((unsigned char *)self) + 0xb8) = fVar17;
  if (ABS(fVar17) < 0.01) {
    *(undefined4 *)(((unsigned char *)self) + 0xb8) = 0;
  }
LAB_004b58cc:
  if (*(LoopScrollAttachment **)(((unsigned char *)self) + 0xa0) != (LoopScrollAttachment *)0x0) {
    LoopScrollAttachment_update(*(LoopScrollAttachment **)(((unsigned char *)self) + 0xa0),fVar14);
  }
  ScrollModule_moveFunc(self,fVar14);
  return;
}


static lift_fn_register lift_reg_ScrollModule_update(0x3b5280UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_update));
