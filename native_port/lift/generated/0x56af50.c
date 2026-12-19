#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LoadTIM @ 0x56af50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Field_LoadTIM(unsigned int*, bool) */

void Field_LoadTIM(uint *param_1,bool param_2)

{
  int iVar1;
  short sVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  PS1_RECT *pPVar5;
  int iVar6;
  uint *puVar7;
  uint uVar8;
  ulong uVar9;
  uint *puVar10;
  short sVar11;
  int iVar12;
  ulong uVar13;
  uint *puVar14;
  uint *puVar15;
  ulong *puVar16;
  ulong uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  
  if (*param_1 != 0x10) {
    return;
  }
  uVar8 = param_1[1];
  if ((uVar8 >> 3 & 1) != 0) {
    uVar9 = (long)*(short *)((long)param_1 + 0x12) * (long)(short)param_1[4];
    puVar7 = (uint *)(param_1 + 5);
    sVar11 = 0x100;
    if (uVar9 < 0x100) {
      sVar11 = (short)uVar9;
    }
    *(short *)(param_1 + 4) = sVar11;
    sVar2 = (short)(uVar9 + 0xff >> 8);
    *(short *)((long)param_1 + 0x12) = sVar2;
    uVar4 = (decltype(uVar4))lift_load(&_UNK_00a02628, 0, 8);
    uVar3 = (decltype(uVar3))lift_load(&_DAT_00a02620, 0, 8);
    if ((param_2) && (uVar8 < 10)) {
      iVar6 = (int)sVar11;
      switch(uVar8) {
      case 0:
      case 8:
        iVar1 = iVar6 + 0xf;
        if (-1 < iVar6) {
          iVar1 = iVar6;
        }
        if (0xf < iVar6) {
          iVar6 = 0;
          puVar10 = (uint *)(puVar7);
          do {
            uVar19 = *(undefined8 *)(puVar10 + 2);
            uVar18 = *(undefined8 *)puVar10;
            iVar6 = iVar6 + 1;
            *(ulong *)(puVar10 + 2) =
                 CONCAT17((byte)((ulong)uVar19 >> 0x38) | (byte)((ulong)uVar4 >> 0x38),
                          CONCAT16((byte)((ulong)uVar19 >> 0x30) | (byte)((ulong)uVar4 >> 0x30),
                                   CONCAT15((byte)((ulong)uVar19 >> 0x28) |
                                            (byte)((ulong)uVar4 >> 0x28),
                                            CONCAT14((byte)((ulong)uVar19 >> 0x20) |
                                                     (byte)((ulong)uVar4 >> 0x20),
                                                     CONCAT13((byte)((ulong)uVar19 >> 0x18) |
                                                              (byte)((ulong)uVar4 >> 0x18),
                                                              CONCAT12((byte)((ulong)uVar19 >> 0x10)
                                                                       | (byte)((ulong)uVar4 >> 0x10
                                                                               ),
                                                                       CONCAT11((byte)((ulong)uVar19
                                                                                      >> 8) |
                                                                                (byte)((ulong)uVar4
                                                                                      >> 8),
                                                                                (byte)uVar19 |
                                                                                (byte)uVar4)))))));
            *(ulong *)puVar10 =
                 CONCAT17((byte)((ulong)uVar18 >> 0x38) | (byte)((ulong)uVar3 >> 0x38),
                          CONCAT16((byte)((ulong)uVar18 >> 0x30) | (byte)((ulong)uVar3 >> 0x30),
                                   CONCAT15((byte)((ulong)uVar18 >> 0x28) |
                                            (byte)((ulong)uVar3 >> 0x28),
                                            CONCAT14((byte)((ulong)uVar18 >> 0x20) |
                                                     (byte)((ulong)uVar3 >> 0x20),
                                                     CONCAT13((byte)((ulong)uVar18 >> 0x18) |
                                                              (byte)((ulong)uVar3 >> 0x18),
                                                              CONCAT12((byte)((ulong)uVar18 >> 0x10)
                                                                       | (byte)((ulong)uVar3 >> 0x10
                                                                               ),
                                                                       CONCAT11((byte)((ulong)uVar18
                                                                                      >> 8) |
                                                                                (byte)((ulong)uVar3
                                                                                      >> 8),
                                                                                (byte)uVar18 |
                                                                                (byte)uVar3)))))));
            *(ulong *)(puVar10 + 6) = *(ulong *)(puVar10 + 6) | 0x8000800080008000;
            *(ulong *)(puVar10 + 4) = *(ulong *)(puVar10 + 4) | 0x8000800080008000;
            puVar10 = (uint *)(puVar10 + 8);
          } while (iVar6 < iVar1 >> 4);
        }
        break;
      case 1:
      case 9:
        if (0 < ((int)(uVar9 + 0xff) << 8) >> 0x10) {
          iVar1 = iVar6;
          if (iVar6 < 0) {
            iVar1 = iVar6 + 1;
          }
          iVar1 = iVar1 >> 1;
          iVar12 = iVar1;
          if (iVar1 < 3) {
            iVar12 = 2;
          }
          uVar9 = (ulong)(iVar12 - 2) + 1;
          uVar13 = uVar9 & 0x1fffffff8;
          iVar12 = 0;
          puVar10 = (uint *)(puVar7);
          do {
            puVar14 = (uint *)(puVar10 + 1);
            *puVar10 = *puVar10 | 0x80000000;
            if (3 < iVar6) {
              if (uVar9 < 8) {
                puVar15 = (uint *)(puVar14);
                uVar8 = 1;
              }
              else {
                puVar15 = (uint *)(puVar14 + uVar13);
                puVar16 = (ulong *)(puVar10 + 5);
                uVar17 = uVar13;
                do {
                  uVar17 = uVar17 - 8;
                  puVar16[-1] = puVar16[-1] | 0x8000800080008000;
                  puVar16[-2] = puVar16[-2] | 0x8000800080008000;
                  puVar16[1] = puVar16[1] | 0x8000800080008000;
                  *puVar16 = *puVar16 | 0x8000800080008000;
                  puVar16 = (ulong *)(puVar16 + 4);
                } while (uVar17 != 0);
                puVar14 = (uint *)(puVar15);
                uVar8 = (uint)uVar13 | 1;
                if (uVar9 == uVar13) goto LAB_0056b070;
              }
              do {
                uVar8 = uVar8 + 1;
                puVar14 = (uint *)(puVar15 + 1);
                *puVar15 = *puVar15 | 0x80008000;
                puVar15 = (uint *)(puVar14);
              } while ((int)uVar8 < iVar1);
            }
LAB_0056b070:
            iVar12 = iVar12 + 1;
            puVar10 = (uint *)(puVar14);
          } while (iVar12 != sVar2);
        }
      }
    }
    XpPs1VRam_loadClut((PS1_RECT *)(param_1 + 3),puVar7);
    uVar8 = param_1[1];
  }
  puVar7 = (uint *)(param_1 + 2);
  if ((uVar8 >> 3 & 1) == 0) {
    pPVar5 = (PS1_RECT *)(param_1 + 3);
  }
  else {
    puVar7 = (uint *)((long)puVar7 + (ulong)*puVar7);
    pPVar5 = (PS1_RECT *)(puVar7 + 1);
  }
  XpPs1VRam_loadImage(pPVar5,puVar7 + 3);
  return;
}


static lift_fn_register lift_reg_Field_LoadTIM(0x46af50UL, (void *)static_cast<void (*)(uint *, bool)>(&Field_LoadTIM));
