#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_00986284(long *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_00986284");
extern "C" undefined8 FUN_00986a94(long *param_1) LIFT_C_LABEL("FUN_00986a94");
long FUN_00986bac(...) LIFT_C_LABEL("FUN_00986bac");
extern "C" unsigned long FUN_00986d58(long *param_1) LIFT_C_LABEL("FUN_00986d58");
namespace switchD_0098765c { const short switchdataD_00a6907c[254] = {198, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, 190, 182, 174, 164, 159, 164, 164, 164, 164, 345, 337, 164, 286, 164, 164, 164, 198, 198, 198, 198, 198, 198, 198, 198, 209, 448, 353, 464, 154, 121, -23, -23, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, -23, -23, -23, -23, -23, -23, -23, -23, 46, -23, -23, -23, -23, -23, 39}; }
// FUN_0098755c @ 0x98755c

undefined8 FUN_0098755c(long *param_1) LIFT_C_LABEL("FUN_0098755c");
undefined8 FUN_0098755c(long *param_1)

{
  ulong uVar1;
  uint uVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  long *plVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  int iVar18;
  long lVar19;
  long lVar20;
  uint *puVar21;
  uint uVar22;
  byte *pbVar23;
  long lVar24;
  undefined8 *puVar25;
  undefined1 *puVar26;
  undefined8 *puVar27;
  ulong uVar28;
  uint uVar29;
  long lVar30;
  long lVar31;
  long lVar32;
  uint uVar33;
  uint *puVar34;
  ushort *puVar35;
  ushort *puVar36;
  byte *pbVar37;
  byte *pbVar38;
  undefined *puVar39;
  long *plVar40;
  uint uVar41;
  
  uVar33 = *(uint *)((long)param_1 + 0x23c);
  if (uVar33 != 0) goto LAB_009875f8;
  if (*(int *)(param_1[0x4d] + 0x18) != 0) goto LAB_00987634;
LAB_009875b0:
  plVar40 = (long *)param_1[5];
  lVar19 = plVar40[1];
  pbVar23 = (byte *)*plVar40;
  if (lVar19 == 0) {
    iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
    if (iVar15 == 0) {
      return 0;
    }
    lVar19 = plVar40[1];
    pbVar23 = (byte *)*plVar40;
    bVar4 = *pbVar23;
  }
  else {
    bVar4 = *pbVar23;
  }
  lVar19 = lVar19 + -1;
  if (lVar19 == 0) {
    iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
    if (iVar15 == 0) {
      return 0;
    }
    lVar19 = plVar40[1];
    pbVar23 = (byte *)*plVar40 + 1;
    bVar5 = *(byte *)*plVar40;
  }
  else {
    bVar5 = pbVar23[1];
    pbVar23 = (byte *)(pbVar23 + 2);
  }
  uVar33 = (uint)bVar5;
  if ((uVar33 != 0xd8) || (bVar4 != 0xff)) {
    lVar24 = *param_1;
    *(uint *)(lVar24 + 0x2c) = (uint)bVar4;
    *(undefined4 *)(lVar24 + 0x28) = 0x37;
    *(uint *)(*param_1 + 0x30) = uVar33;
    lift_icall((void *)(*param_1), param_1);
  }
  *(uint *)((long)param_1 + 0x23c) = uVar33;
  *plVar40 = (long)pbVar23;
  plVar40[1] = lVar19 + -1;
LAB_009875f8:
  uVar16 = uVar33 - 1;
  if (uVar16 < 0xfe) goto LAB_00987650;
switchD_0098765c_caseD_987604:
  do {
    lVar19 = *param_1;
    *(uint *)(lVar19 + 0x2c) = uVar33;
    *(undefined4 *)(lVar19 + 0x28) = 0x46;
    lift_icall((void *)(*param_1), param_1);
    *(undefined4 *)((long)param_1 + 0x23c) = 0;
    while( true ) {
      if (*(int *)(param_1[0x4d] + 0x18) == 0) goto LAB_009875b0;
LAB_00987634:
      iVar15 = FUN_00986bac(param_1);
      if (iVar15 == 0) {
        return 0;
      }
      uVar33 = *(uint *)((long)param_1 + 0x23c);
      uVar16 = uVar33 - 1;
      if (0xfd < uVar16) break;
LAB_00987650:
      switch((long)(short)(switchD_0098765c::switchdataD_00a6907c)[uVar16] * 4 + 0x987660) {
      default:
        goto switchD_0098765c_caseD_987604;
      case 0x9876fc:
        iVar15 = lift_icall((void *)(param_1[0x4d] + 0x28), param_1);
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987718:
        plVar40 = (long *)param_1[5];
        pbVar23 = (byte *)*plVar40;
        lVar19 = plVar40[1];
        if (*(int *)(param_1[0x4d] + 0x1c) == 0) {
          lVar24 = *param_1;
          *(undefined4 *)(lVar24 + 0x28) = 0x3c;
          strncpy((char *)(lVar24 + 0x2c),"LSE",0x50);
          lift_icall((void *)(*param_1), param_1);
        }
        if ((int)param_1[7] < 3) {
LAB_009877f0:
          puVar25 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar25 + 5) = 0x1c;
          lift_fcall((unsigned long)(*puVar25), param_1);
        }
        else {
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          else {
            pbVar23 = (byte *)(pbVar23 + 1);
          }
          lVar19 = lVar19 + -1;
          if (CONCAT11(bVar4,*pbVar23) != 0x18) {
            puVar25 = (undefined8 *)*param_1;
            *(undefined4 *)(puVar25 + 5) = 0xc;
            lift_fcall((unsigned long)(*puVar25), param_1);
          }
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          else {
            pbVar23 = (byte *)(pbVar23 + 1);
          }
          lVar19 = lVar19 + -1;
          if (*pbVar23 != 0xd) {
            lVar24 = *param_1;
            *(undefined4 *)(lVar24 + 0x2c) = *(undefined4 *)((long)param_1 + 0x23c);
            *(undefined4 *)(lVar24 + 0x28) = 0x46;
            lift_icall((void *)(*param_1), param_1);
          }
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          else {
            pbVar23 = (byte *)(pbVar23 + 1);
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          else {
            pbVar38 = (byte *)(pbVar23 + 1);
          }
          lVar19 = lVar19 + -1;
          pbVar37 = (byte *)(pbVar38 + 1);
          pbVar23 = (byte *)(pbVar37);
          if (CONCAT11(bVar4,*pbVar38) != 0xff) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar37 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          pbVar38 = (byte *)(pbVar37 + 1);
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38);
          if (*pbVar37 != 3) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          puVar21 = (uint *)param_1[0x26];
          pbVar23 = (byte *)(pbVar38 + 1);
          lVar19 = lVar19 + -1;
          if ((uint)*pbVar38 != puVar21[0x18]) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
            puVar21 = (uint *)param_1[0x26];
          }
          bVar4 = *pbVar23;
          pbVar23 = (byte *)(pbVar23 + 1);
          lVar19 = lVar19 + -1;
          if ((uint)bVar4 != *puVar21) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
            puVar21 = (uint *)param_1[0x26];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar23 + 1);
          if ((uint)bVar4 != puVar21[0x30]) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          pbVar23 = (byte *)(pbVar23 + 1);
          lVar19 = lVar19 + -1;
          if (bVar4 != 0x80) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 0) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 0) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar23 + 1);
          if (bVar4 != 0) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 1) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 0) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar23 + 1);
          if (bVar4 != 0) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 1) goto LAB_009877f0;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          pbVar38 = (byte *)(pbVar23 + 1);
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar38 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          pbVar23 = (byte *)(pbVar38 + 1);
          if (CONCAT11(bVar4,*pbVar38) != 0) goto LAB_009877f0;
        }
        *(undefined4 *)((long)param_1 + 0x18c) = 1;
        *plVar40 = (long)pbVar23;
        plVar40[1] = lVar19;
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987820:
        iVar15 = lift_icall((void *)(param_1[0x4d] + (long)(int)(uVar33 - 0xe0) * 8 + 0x30), param_1);
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987844:
        puVar25 = (undefined8 *)param_1[5];
        lVar19 = puVar25[1];
        puVar26 = (undefined1 *)*puVar25;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(puVar25[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*puVar25;
          lVar19 = puVar25[1];
        }
        uVar6 = *puVar26;
        lVar19 = lVar19 + -1;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(puVar25[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*puVar25;
          lVar19 = puVar25[1];
        }
        else {
          puVar26 = (undefined1 *)(puVar26 + 1);
        }
        lVar19 = lVar19 + -1;
        if (CONCAT11(uVar6,*puVar26) != 4) {
          puVar27 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar27 + 5) = 0xc;
          lift_fcall((unsigned long)(*puVar27), param_1);
        }
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(puVar25[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*puVar25;
          lVar19 = puVar25[1];
        }
        else {
          puVar26 = (undefined1 *)(puVar26 + 1);
        }
        uVar6 = *puVar26;
        lVar19 = lVar19 + -1;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(puVar25[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*puVar25;
          lVar19 = puVar25[1];
        }
        else {
          puVar26 = (undefined1 *)(puVar26 + 1);
        }
        lVar24 = *param_1;
        uVar3 = *puVar26;
        *(uint *)(lVar24 + 0x2c) = (uint)(ulong)CONCAT11(uVar6,uVar3);
        *(undefined4 *)(lVar24 + 0x28) = 0x54;
        lift_icall((void *)(*param_1 + 8), param_1,1);
        *(uint *)((long)param_1 + 0x174) = (uint)(ulong)CONCAT11(uVar6,uVar3);
        *puVar25 = (undefined8)(puVar26 + 1);
        puVar25[1] = (undefined8)(lVar19 + -1);
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x9878c8:
        iVar15 = FUN_00986a94((long *)(param_1));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x9878dc:
        iVar15 = FUN_00986d58((long *)(param_1));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x9878f0:
        lVar19 = *param_1;
        *(uint *)(lVar19 + 0x2c) = uVar33;
        *(undefined4 *)(lVar19 + 0x28) = 0x3f;
        lift_icall((void *)(*param_1), param_1);
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987918:
        iVar15 = FUN_00986284((long *)(param_1), (undefined4)(0), (undefined4)(1), (undefined4)(0));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987938:
        iVar15 = FUN_00986284((long *)(param_1), (undefined4)(0), (undefined4)(0), (undefined4)(0));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987958:
        iVar15 = FUN_00986284((long *)(param_1), (undefined4)(1), (undefined4)(0), (undefined4)(0));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987978:
        lVar19 = *param_1;
        *(uint *)(lVar19 + 0x2c) = uVar33;
        *(undefined4 *)(lVar19 + 0x28) = 0x5e;
        lift_icall((void *)(*param_1 + 8), param_1,1);
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x9879a4:
        lVar19 = *param_1;
        *(undefined4 *)(lVar19 + 0x28) = 0x68;
        lift_icall((void *)(lVar19 + 8), param_1,1);
        lVar19 = param_1[0x4d];
        if (*(int *)(lVar19 + 0x18) != 0) {
          puVar25 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar25 + 5) = 0x40;
          lift_fcall((unsigned long)(*puVar25), param_1);
          lVar19 = param_1[0x4d];
        }
        *(undefined1 *)((long)param_1 + 0x154) = 1;
        *(undefined1 *)((long)param_1 + 0x155) = 1;
        *(undefined1 *)((long)param_1 + 0x156) = 1;
        *(undefined1 *)((long)param_1 + 0x157) = 1;
        *(undefined1 *)(param_1 + 0x2b) = 1;
        *(undefined1 *)((long)param_1 + 0x159) = 1;
        *(undefined1 *)((long)param_1 + 0x15a) = 1;
        *(undefined1 *)((long)param_1 + 0x15b) = 1;
        *(undefined1 *)((long)param_1 + 0x15c) = 1;
        *(undefined1 *)((long)param_1 + 0x15d) = 1;
        *(undefined1 *)((long)param_1 + 0x15e) = 1;
        *(undefined1 *)((long)param_1 + 0x144) = 0;
        *(undefined1 *)((long)param_1 + 0x164) = 5;
        *(undefined1 *)((long)param_1 + 0x145) = 0;
        *(undefined1 *)((long)param_1 + 0x165) = 5;
        *(undefined1 *)((long)param_1 + 0x146) = 0;
        *(undefined1 *)((long)param_1 + 0x166) = 5;
        *(undefined1 *)((long)param_1 + 0x147) = 0;
        *(undefined1 *)((long)param_1 + 0x167) = 5;
        *(undefined1 *)(param_1 + 0x29) = 0;
        *(undefined1 *)(param_1 + 0x2d) = 5;
        *(undefined1 *)((long)param_1 + 0x149) = 0;
        *(undefined1 *)((long)param_1 + 0x169) = 5;
        *(undefined1 *)((long)param_1 + 0x14a) = 0;
        *(undefined1 *)((long)param_1 + 0x16a) = 5;
        *(undefined1 *)((long)param_1 + 0x14b) = 0;
        *(undefined1 *)((long)param_1 + 0x16b) = 5;
        *(undefined1 *)((long)param_1 + 0x14c) = 0;
        *(undefined1 *)((long)param_1 + 0x16c) = 5;
        *(undefined1 *)((long)param_1 + 0x14d) = 0;
        *(undefined1 *)((long)param_1 + 0x16d) = 5;
        *(undefined1 *)((long)param_1 + 0x14e) = 0;
        *(undefined1 *)((long)param_1 + 0x16e) = 5;
        *(undefined1 *)((long)param_1 + 0x14f) = 0;
        *(undefined1 *)((long)param_1 + 0x15f) = 1;
        *(undefined1 *)(param_1 + 0x2c) = 1;
        *(undefined1 *)((long)param_1 + 0x161) = 1;
        *(undefined1 *)((long)param_1 + 0x162) = 1;
        *(undefined1 *)((long)param_1 + 0x163) = 1;
        *(undefined1 *)((long)param_1 + 0x17c) = 1;
        *(undefined1 *)((long)param_1 + 0x17d) = 1;
        *(undefined1 *)((long)param_1 + 0x16f) = 5;
        *(undefined1 *)(param_1 + 0x2a) = 0;
        *(undefined1 *)(param_1 + 0x2e) = 5;
        *(undefined1 *)((long)param_1 + 0x151) = 0;
        *(undefined1 *)((long)param_1 + 0x171) = 5;
        *(undefined1 *)((long)param_1 + 0x152) = 0;
        *(undefined1 *)((long)param_1 + 0x172) = 5;
        *(undefined1 *)((long)param_1 + 0x153) = 0;
        *(undefined1 *)((long)param_1 + 0x173) = 5;
        *(undefined4 *)((long)param_1 + 0x174) = 0;
        *(undefined4 *)((long)param_1 + 0x3c) = 0;
        *(undefined4 *)((long)param_1 + 0x18c) = 0;
        *(undefined4 *)(param_1 + 0x32) = 0;
        *(undefined4 *)(param_1 + 0x2f) = 0;
        *(undefined1 *)((long)param_1 + 0x17e) = 0;
        *(undefined2 *)(param_1 + 0x30) = 1;
        *(undefined2 *)((long)param_1 + 0x182) = 1;
        *(undefined4 *)((long)param_1 + 0x184) = 0;
        *(undefined1 *)(param_1 + 0x31) = 0;
        *(undefined4 *)(lVar19 + 0x18) = 1;
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987ad8:
        plVar40 = (long *)param_1[5];
        lVar19 = plVar40[1];
        puVar26 = (undefined1 *)*plVar40;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*plVar40;
          lVar19 = plVar40[1];
        }
        uVar6 = *puVar26;
        lVar19 = lVar19 + -1;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          pbVar23 = (byte *)*plVar40;
          lVar19 = plVar40[1];
        }
        else {
          pbVar23 = (byte *)(puVar26 + 1);
        }
        uVar1 = (ulong)CONCAT11(uVar6,*pbVar23);
        while( true ) {
          uVar1 = uVar1 - 2;
          pbVar23 = (byte *)(pbVar23 + 1);
          lVar19 = lVar19 + -1;
          if ((long)uVar1 < 1) break;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar19 = lVar19 + -1;
          bVar4 = *pbVar23;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          else {
            pbVar23 = (byte *)(pbVar23 + 1);
          }
          lVar24 = *param_1;
          bVar5 = *pbVar23;
          *(uint *)(lVar24 + 0x2c) = (uint)bVar4;
          *(undefined4 *)(lVar24 + 0x28) = 0x51;
          *(uint *)(*param_1 + 0x30) = (uint)bVar5;
          lift_icall((void *)(*param_1 + 8), param_1,1);
          if (0x1f < bVar4) {
            lVar24 = *param_1;
            *(uint *)(lVar24 + 0x2c) = (uint)bVar4;
            *(undefined4 *)(lVar24 + 0x28) = 0x1d;
            lift_icall((void *)(*param_1), param_1);
          }
          uVar33 = (uint)bVar4;
          if (bVar4 < 0x10) {
            uVar16 = bVar5 & 0xf;
            *(char *)((long)param_1 + (long)(int)uVar33 + 0x144) = (char)uVar16;
            *(byte *)((long)param_1 + (long)(int)uVar33 + 0x154) = bVar5 >> 4;
            if (bVar5 >> 4 < uVar16) {
              lVar24 = *param_1;
              *(uint *)(lVar24 + 0x2c) = (uint)bVar5;
              *(undefined4 *)(lVar24 + 0x28) = 0x1e;
              lift_icall((void *)(*param_1), param_1);
            }
          }
          else {
            *(byte *)((long)param_1 + (long)(int)(uVar33 - 0x10) + 0x164) = bVar5;
          }
        }
        if (uVar1 != 0) {
          puVar25 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar25 + 5) = 0xc;
          lift_fcall((unsigned long)(*puVar25), param_1);
        }
        *plVar40 = (long)pbVar23;
        plVar40[1] = lVar19;
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987ba4:
        iVar15 = FUN_00986284((long *)(param_1), (undefined4)(0), (undefined4)(1), (undefined4)(1));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987bc4:
        iVar15 = FUN_00986284((long *)(param_1), (undefined4)(0), (undefined4)(0), (undefined4)(1));
        if (iVar15 == 0) {
          return 0;
        }
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        break;
      case 0x987be4:
        plVar40 = (long *)param_1[5];
        puVar26 = (undefined1 *)*plVar40;
        lVar19 = plVar40[1];
        if (*(int *)(param_1[0x4d] + 0x1c) == 0) {
          lVar24 = *param_1;
          *(undefined4 *)(lVar24 + 0x28) = 0x3c;
          strncpy((char *)(lVar24 + 0x2c),"SOS",0x50);
          lift_icall((void *)(*param_1), param_1);
        }
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*plVar40;
          lVar19 = plVar40[1];
        }
        uVar6 = *puVar26;
        lVar19 = lVar19 + -1;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*plVar40;
          lVar19 = plVar40[1];
        }
        else {
          puVar26 = (undefined1 *)(puVar26 + 1);
        }
        uVar3 = *puVar26;
        lVar19 = lVar19 + -1;
        pbVar23 = (byte *)(puVar26 + 1);
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          pbVar23 = (byte *)*plVar40;
          lVar19 = plVar40[1];
        }
        lVar24 = *param_1;
        bVar4 = *pbVar23;
        lVar19 = lVar19 + -1;
        *(uint *)(lVar24 + 0x2c) = (uint)bVar4;
        pbVar23 = (byte *)(pbVar23 + 1);
        *(undefined4 *)(lVar24 + 0x28) = 0x69;
        lift_icall((void *)(*param_1 + 8), param_1,1);
        uVar33 = (uint)bVar4;
        uVar16 = (uint)bVar4;
        if (((uint)(ulong)CONCAT11(uVar6,uVar3) == (bVar4 + 3) * 2) && (uVar16 == 4 || bVar4 < 4)) {
          if (uVar33 == 0) {
            if (*(int *)((long)param_1 + 0x13c) == 0) goto LAB_00988088;
            *(undefined4 *)(param_1 + 0x38) = 0;
            goto LAB_00987c98;
          }
        }
        else {
LAB_00988088:
          puVar25 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar25 + 5) = 0xc;
          lift_fcall((unsigned long)(*puVar25), param_1);
        }
        *(uint *)(param_1 + 0x38) = uVar33;
        if (uVar16 == 0) goto LAB_00987c98;
        plVar14 = (long *)(param_1 + 0x39);
        uVar41 = 0;
        goto joined_r0x009880b8;
      case 0x987d60:
        lVar19 = *param_1;
        *(undefined4 *)(lVar19 + 0x28) = 0x57;
        lift_icall((void *)(lVar19 + 8), param_1,1);
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
        return 2;
      case 0x987da0:
        plVar40 = (long *)param_1[5];
        lVar19 = plVar40[1];
        puVar26 = (undefined1 *)*plVar40;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*plVar40;
          lVar19 = plVar40[1];
        }
        uVar6 = *puVar26;
        lVar19 = lVar19 + -1;
        if (lVar19 == 0) {
          iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
          if (iVar15 == 0) {
            return 0;
          }
          puVar26 = (undefined1 *)*plVar40;
          lVar19 = plVar40[1];
        }
        else {
          puVar26 = (undefined1 *)(puVar26 + 1);
        }
        lVar19 = lVar19 + -1;
        pbVar23 = (byte *)(puVar26 + 1);
        lVar24 = (ulong)CONCAT11(uVar6,*puVar26) - 2;
        while (0 < lVar24) {
          lVar20 = lVar24 + -1;
          if (lVar19 == 0) {
            iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
            if (iVar15 == 0) {
              return 0;
            }
            pbVar23 = (byte *)*plVar40;
            lVar19 = plVar40[1];
          }
          lVar24 = *param_1;
          bVar4 = *pbVar23;
          lVar19 = lVar19 + -1;
          uVar33 = bVar4 & 0xf;
          *(uint *)(lVar24 + 0x2c) = uVar33;
          *(undefined4 *)(lVar24 + 0x28) = 0x53;
          iVar15 = (int)(uint)bVar4 >> 4;
          pbVar23 = (byte *)(pbVar23 + 1);
          *(int *)(*param_1 + 0x30) = iVar15;
          lift_icall((void *)(*param_1 + 8), param_1,1);
          if (3 < uVar33) {
            lVar24 = *param_1;
            *(uint *)(lVar24 + 0x2c) = uVar33;
            *(undefined4 *)(lVar24 + 0x28) = 0x20;
            lift_icall((void *)(*param_1), param_1);
          }
          puVar35 = (ushort *)param_1[(ulong)uVar33 + 0x19];
          if (puVar35 == (ushort *)0x0) {
            puVar35 = (ushort *)jpeg_alloc_quant_table(param_1);
            param_1[(ulong)uVar33 + 0x19] = (long)puVar35;
          }
          if (iVar15 == 0) {
            if (lVar20 < 0x40) {
              uVar1 = -((ulong)puVar35 >> 1 & 7) & 7;
              if (uVar1 == 0) {
                lVar24 = 0x40;
                uVar28 = 0;
                lVar30 = 0x40;
                lVar32 = 8;
                lVar31 = 0x40;
              }
              else {
                *puVar35 = 1;
                uVar28 = uVar1;
                if (uVar1 == 1) {
                  lVar24 = 0x3f;
                }
                else {
                  puVar35[1] = 1;
                  if (uVar1 == 2) {
                    lVar24 = 0x3e;
                  }
                  else {
                    puVar35[2] = 1;
                    if (uVar1 == 3) {
                      lVar24 = 0x3d;
                    }
                    else {
                      puVar35[3] = 1;
                      if (uVar1 == 4) {
                        lVar24 = 0x3c;
                      }
                      else {
                        puVar35[4] = 1;
                        if (uVar1 == 5) {
                          lVar24 = 0x3b;
                        }
                        else {
                          puVar35[5] = 1;
                          if (uVar1 == 7) {
                            puVar35[6] = 1;
                            lVar24 = 0x39;
                          }
                          else {
                            lVar24 = 0x3a;
                            uVar28 = 6;
                          }
                        }
                      }
                    }
                  }
                }
                lVar32 = 7;
                lVar30 = 0x40 - uVar1;
                lVar31 = 0x38;
              }
              puVar36 = (ushort *)(puVar35 + uVar1);
              puVar36[4] = 1;
              puVar36[5] = 1;
              puVar36[6] = 1;
              puVar36[7] = 1;
              puVar36[0] = 1;
              puVar36[1] = 1;
              puVar36[2] = 1;
              puVar36[3] = 1;
              puVar36[0xc] = 1;
              puVar36[0xd] = 1;
              puVar36[0xe] = 1;
              puVar36[0xf] = 1;
              puVar36[8] = 1;
              puVar36[9] = 1;
              puVar36[10] = 1;
              puVar36[0xb] = 1;
              puVar36[0x14] = 1;
              puVar36[0x15] = 1;
              puVar36[0x16] = 1;
              puVar36[0x17] = 1;
              puVar36[0x10] = 1;
              puVar36[0x11] = 1;
              puVar36[0x12] = 1;
              puVar36[0x13] = 1;
              puVar36[0x1c] = 1;
              puVar36[0x1d] = 1;
              puVar36[0x1e] = 1;
              puVar36[0x1f] = 1;
              puVar36[0x18] = 1;
              puVar36[0x19] = 1;
              puVar36[0x1a] = 1;
              puVar36[0x1b] = 1;
              puVar36[0x24] = 1;
              puVar36[0x25] = 1;
              puVar36[0x26] = 1;
              puVar36[0x27] = 1;
              puVar36[0x20] = 1;
              puVar36[0x21] = 1;
              puVar36[0x22] = 1;
              puVar36[0x23] = 1;
              puVar36[0x2c] = 1;
              puVar36[0x2d] = 1;
              puVar36[0x2e] = 1;
              puVar36[0x2f] = 1;
              puVar36[0x28] = 1;
              puVar36[0x29] = 1;
              puVar36[0x2a] = 1;
              puVar36[0x2b] = 1;
              puVar36[0x34] = 1;
              puVar36[0x35] = 1;
              puVar36[0x36] = 1;
              puVar36[0x37] = 1;
              puVar36[0x30] = 1;
              puVar36[0x31] = 1;
              puVar36[0x32] = 1;
              puVar36[0x33] = 1;
              if (lVar32 == 8) {
                puVar36[0x3c] = 1;
                puVar36[0x3d] = 1;
                puVar36[0x3e] = 1;
                puVar36[0x3f] = 1;
                puVar36[0x38] = 1;
                puVar36[0x39] = 1;
                puVar36[0x3a] = 1;
                puVar36[0x3b] = 1;
              }
              lVar32 = lVar31 + uVar28;
              lVar24 = lVar24 - lVar31;
              if (lVar31 != lVar30) {
                puVar35[lVar32] = 1;
                if (lVar24 != 1) {
                  puVar35[lVar32 + 1] = 1;
                  if (lVar24 != 2) {
                    puVar35[lVar32 + 2] = 1;
                    if (lVar24 != 3) {
                      puVar35[lVar32 + 3] = 1;
                      if (lVar24 != 4) {
                        puVar35[lVar32 + 4] = 1;
                        if (lVar24 != 5) {
                          puVar35[lVar32 + 5] = 1;
                          if (lVar24 != 6) {
                            puVar35[lVar32 + 6] = 1;
                          }
                        }
                      }
                    }
                  }
                }
              }
              lVar30 = lVar20;
              goto LAB_00987fb8;
            }
LAB_00988328:
            lVar30 = 0x40;
LAB_0098832c:
            puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order_00bc1ef8, 0, 8);
LAB_00988334:
            lVar24 = 0;
            if (iVar15 != 0) {
              if (lVar19 == 0) goto LAB_00988384;
              do {
                bVar4 = *pbVar23;
                while( true ) {
                  lVar19 = lVar19 + -1;
                  pbVar38 = (byte *)(pbVar23 + 1);
                  if (lVar19 == 0) {
                    iVar18 = lift_fcall((unsigned long)(plVar40[3]), param_1);
                    if (iVar18 == 0) {
                      return 0;
                    }
                    pbVar38 = (byte *)*plVar40;
                    lVar19 = plVar40[1];
                  }
                  lVar31 = lVar24 * 4;
                  lVar24 = lVar24 + 1;
                  lVar19 = lVar19 + -1;
                  pbVar23 = (byte *)(pbVar38 + 1);
                  puVar35[*(int *)(puVar39 + lVar31)] = CONCAT11(bVar4,*pbVar38);
                  if (lVar30 <= lVar24) goto LAB_00987fd4;
                  if (lVar19 != 0) break;
LAB_00988384:
                  iVar18 = lift_fcall((unsigned long)(plVar40[3]), param_1);
                  if (iVar18 == 0) {
                    return 0;
                  }
                  pbVar23 = (byte *)*plVar40;
                  lVar19 = plVar40[1];
                  bVar4 = *pbVar23;
                }
              } while( true );
            }
            do {
              if (lVar19 == 0) {
                iVar18 = lift_fcall((unsigned long)(plVar40[3]), param_1);
                if (iVar18 == 0) {
                  return 0;
                }
                pbVar23 = (byte *)*plVar40;
                lVar19 = plVar40[1];
              }
              lVar31 = lVar24 * 4;
              lVar24 = lVar24 + 1;
              bVar4 = *pbVar23;
              lVar19 = lVar19 + -1;
              pbVar23 = (byte *)(pbVar23 + 1);
              puVar35[*(int *)(puVar39 + lVar31)] = (ushort)bVar4;
            } while (lVar24 < lVar30);
          }
          else {
            if (0x7f < lVar20) goto LAB_00988328;
            uVar1 = -((ulong)puVar35 >> 1 & 7) & 7;
            if (uVar1 == 0) {
              lVar24 = 0x40;
              uVar28 = 0;
              lVar30 = 0x40;
              lVar32 = 8;
              lVar31 = 0x40;
            }
            else {
              *puVar35 = 1;
              uVar28 = uVar1;
              if (uVar1 == 1) {
                lVar24 = 0x3f;
              }
              else {
                puVar35[1] = 1;
                if (uVar1 == 2) {
                  lVar24 = 0x3e;
                }
                else {
                  puVar35[2] = 1;
                  if (uVar1 == 3) {
                    lVar24 = 0x3d;
                  }
                  else {
                    puVar35[3] = 1;
                    if (uVar1 == 4) {
                      lVar24 = 0x3c;
                    }
                    else {
                      puVar35[4] = 1;
                      if (uVar1 == 5) {
                        lVar24 = 0x3b;
                      }
                      else {
                        puVar35[5] = 1;
                        if (uVar1 == 7) {
                          puVar35[6] = 1;
                          lVar24 = 0x39;
                        }
                        else {
                          lVar24 = 0x3a;
                          uVar28 = 6;
                        }
                      }
                    }
                  }
                }
              }
              lVar32 = 7;
              lVar30 = 0x40 - uVar1;
              lVar31 = 0x38;
            }
            puVar36 = (ushort *)(puVar35 + uVar1);
            puVar36[4] = 1;
            puVar36[5] = 1;
            puVar36[6] = 1;
            puVar36[7] = 1;
            puVar36[0] = 1;
            puVar36[1] = 1;
            puVar36[2] = 1;
            puVar36[3] = 1;
            puVar36[0xc] = 1;
            puVar36[0xd] = 1;
            puVar36[0xe] = 1;
            puVar36[0xf] = 1;
            puVar36[8] = 1;
            puVar36[9] = 1;
            puVar36[10] = 1;
            puVar36[0xb] = 1;
            puVar36[0x14] = 1;
            puVar36[0x15] = 1;
            puVar36[0x16] = 1;
            puVar36[0x17] = 1;
            puVar36[0x10] = 1;
            puVar36[0x11] = 1;
            puVar36[0x12] = 1;
            puVar36[0x13] = 1;
            puVar36[0x1c] = 1;
            puVar36[0x1d] = 1;
            puVar36[0x1e] = 1;
            puVar36[0x1f] = 1;
            puVar36[0x18] = 1;
            puVar36[0x19] = 1;
            puVar36[0x1a] = 1;
            puVar36[0x1b] = 1;
            puVar36[0x24] = 1;
            puVar36[0x25] = 1;
            puVar36[0x26] = 1;
            puVar36[0x27] = 1;
            puVar36[0x20] = 1;
            puVar36[0x21] = 1;
            puVar36[0x22] = 1;
            puVar36[0x23] = 1;
            puVar36[0x2c] = 1;
            puVar36[0x2d] = 1;
            puVar36[0x2e] = 1;
            puVar36[0x2f] = 1;
            puVar36[0x28] = 1;
            puVar36[0x29] = 1;
            puVar36[0x2a] = 1;
            puVar36[0x2b] = 1;
            puVar36[0x34] = 1;
            puVar36[0x35] = 1;
            puVar36[0x36] = 1;
            puVar36[0x37] = 1;
            puVar36[0x30] = 1;
            puVar36[0x31] = 1;
            puVar36[0x32] = 1;
            puVar36[0x33] = 1;
            if (lVar32 == 8) {
              puVar36[0x3c] = 1;
              puVar36[0x3d] = 1;
              puVar36[0x3e] = 1;
              puVar36[0x3f] = 1;
              puVar36[0x38] = 1;
              puVar36[0x39] = 1;
              puVar36[0x3a] = 1;
              puVar36[0x3b] = 1;
            }
            lVar32 = lVar31 + uVar28;
            lVar24 = lVar24 - lVar31;
            if (lVar31 != lVar30) {
              puVar35[lVar32] = 1;
              if (lVar24 != 1) {
                puVar35[lVar32 + 1] = 1;
                if (lVar24 != 2) {
                  puVar35[lVar32 + 2] = 1;
                  if (lVar24 != 3) {
                    puVar35[lVar32 + 3] = 1;
                    if (lVar24 != 4) {
                      puVar35[lVar32 + 4] = 1;
                      if (lVar24 != 5) {
                        puVar35[lVar32 + 5] = 1;
                        if (lVar24 != 6) {
                          puVar35[lVar32 + 6] = 1;
                        }
                      }
                    }
                  }
                }
              }
            }
            lVar30 = lVar20 >> 1;
LAB_00987fb8:
            if (lVar30 - 4U < 0x2e) {
              switch(lVar30 - 4U & 0xffffffff) {
              case 0:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order2_00bc3ce8, 0, 8);
                break;
              default:
                goto switchD_00988684_caseD_1;
              case 5:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order3_00bc1798, 0, 8);
                break;
              case 0xc:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order4_00bc2410, 0, 8);
                break;
              case 0x15:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order5_00bbfe60, 0, 8);
                break;
              case 0x20:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order6_00bc0b70, 0, 8);
                break;
              case 0x2d:
                puVar39 = (decltype(puVar39))lift_load(&PTR_jpeg_natural_order7_00bc4878, 0, 8);
              }
              goto LAB_00988334;
            }
switchD_00988684_caseD_1:
            if (lVar30 != 0) goto LAB_0098832c;
          }
LAB_00987fd4:
          lVar24 = *param_1;
          if (1 < *(int *)(lVar24 + 0x7c)) {
            puVar36 = (ushort *)(puVar35);
            while( true ) {
              uVar7 = *puVar36;
              uVar8 = puVar36[1];
              uVar9 = puVar36[2];
              uVar10 = puVar36[3];
              uVar11 = puVar36[4];
              uVar12 = puVar36[5];
              uVar13 = puVar36[6];
              *(uint *)(lVar24 + 0x48) = (uint)puVar36[7];
              *(uint *)(lVar24 + 0x2c) = (uint)uVar7;
              *(uint *)(lVar24 + 0x30) = (uint)uVar8;
              *(uint *)(lVar24 + 0x34) = (uint)uVar9;
              *(uint *)(lVar24 + 0x38) = (uint)uVar10;
              *(uint *)(lVar24 + 0x3c) = (uint)uVar11;
              *(uint *)(lVar24 + 0x40) = (uint)uVar12;
              *(uint *)(lVar24 + 0x44) = (uint)uVar13;
              *(undefined4 *)(lVar24 + 0x28) = 0x5f;
              lift_icall((void *)(lVar24 + 8), param_1,2);
              if (puVar36 + 8 == puVar35 + 0x40) break;
              lVar24 = *param_1;
              puVar36 = (ushort *)(puVar36 + 8);
            }
          }
          lVar24 = (lVar20 - lVar30) - lVar30;
          if (iVar15 == 0) {
            lVar24 = lVar20 - lVar30;
          }
        }
        if (lVar24 != 0) {
          puVar25 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar25 + 5) = 0xc;
          lift_fcall((unsigned long)(*puVar25), param_1);
        }
        *plVar40 = (long)pbVar23;
        plVar40[1] = lVar19;
        *(undefined4 *)((long)param_1 + 0x23c) = 0;
      }
    }
  } while( true );
joined_r0x009880b8:
  if (lVar19 == 0) {
    iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
    if (iVar15 == 0) {
      return 0;
    }
    pbVar23 = (byte *)*plVar40;
    lVar19 = plVar40[1];
  }
  lVar19 = lVar19 + -1;
  bVar4 = *pbVar23;
  uVar29 = (uint)bVar4;
  if (uVar41 == 0) {
LAB_00988120:
    iVar15 = (int)param_1[7];
    puVar34 = (uint *)param_1[0x26];
    puVar21 = (uint *)(puVar34);
    if (iVar15 < 1) goto LAB_0098816c;
LAB_00988130:
    if (*puVar21 != uVar29) {
      puVar34 = (uint *)(puVar21 + ((ulong)(iVar15 - 1) + 1) * 0x18);
      do {
        puVar21 = (uint *)(puVar21 + 0x18);
        if (puVar21 == puVar34) goto LAB_0098816c;
      } while (*puVar21 != uVar29);
    }
  }
  else {
    uVar2 = *(uint *)param_1[0x39];
    if (bVar4 != uVar2) {
      if (uVar41 != 1) {
        uVar22 = *(uint *)param_1[0x3a];
        if (bVar4 == uVar22) goto LAB_00988298;
        if (uVar41 != 2) {
          uVar17 = *(uint *)param_1[0x3b];
          if ((bVar4 == uVar17) || ((uVar41 == 4 && ((uint)bVar4 == *(uint *)param_1[0x3c])))) {
            uVar29 = uVar22;
            if ((int)uVar22 < (int)uVar2) {
              uVar29 = uVar2;
            }
            goto LAB_009882b0;
          }
        }
      }
      goto LAB_00988120;
    }
    if (uVar41 != 1) {
      uVar22 = *(uint *)param_1[0x3a];
LAB_00988298:
      uVar29 = uVar22;
      if ((int)uVar22 < (int)uVar2) {
        uVar29 = uVar2;
      }
      if (uVar41 != 2) {
        uVar17 = *(uint *)param_1[0x3b];
LAB_009882b0:
        if ((int)uVar29 < (int)uVar17) {
          uVar29 = uVar17;
        }
        if (uVar41 == 4) {
          if ((int)uVar29 < (int)*(uint *)param_1[0x3c]) {
            uVar29 = *(uint *)param_1[0x3c];
          }
        }
      }
    }
    iVar15 = (int)param_1[7];
    uVar29 = uVar29 + 1;
    puVar34 = (uint *)param_1[0x26];
    puVar21 = (uint *)(puVar34);
    if (0 < iVar15) goto LAB_00988130;
LAB_0098816c:
    lVar24 = *param_1;
    *(uint *)(lVar24 + 0x2c) = uVar29;
    *(undefined4 *)(lVar24 + 0x28) = 4;
    lift_icall((void *)(*param_1), param_1);
    puVar21 = (uint *)(puVar34);
  }
  *plVar14 = (long)puVar21;
  pbVar23 = (byte *)(pbVar23 + 1);
  if (lVar19 == 0) {
    iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
    if (iVar15 == 0) {
      return 0;
    }
    pbVar23 = (byte *)*plVar40;
    lVar19 = plVar40[1];
  }
  bVar4 = *pbVar23;
  lVar24 = *param_1;
  puVar21[5] = (int)(uint)bVar4 >> 4;
  puVar21[6] = bVar4 & 0xf;
  uVar41 = uVar41 + 1;
  *(uint *)(lVar24 + 0x2c) = *puVar21;
  pbVar23 = (byte *)(pbVar23 + 1);
  lVar19 = lVar19 + -1;
  plVar14 = (long *)(plVar14 + 1);
  *(uint *)(lVar24 + 0x30) = puVar21[5];
  *(uint *)(lVar24 + 0x34) = puVar21[6];
  *(undefined4 *)(lVar24 + 0x28) = 0x6a;
  lift_icall((void *)(lVar24 + 8), param_1);
  if (uVar16 == uVar41) {
LAB_00987c98:
    if (lVar19 == 0) {
      iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
      if (iVar15 == 0) {
        return 0;
      }
      pbVar23 = (byte *)*plVar40;
      lVar19 = plVar40[1];
    }
    lVar19 = lVar19 + -1;
    *(uint *)((long)param_1 + 0x21c) = (uint)*pbVar23;
    if (lVar19 == 0) {
      iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
      if (iVar15 == 0) {
        return 0;
      }
      pbVar23 = (byte *)*plVar40;
      lVar19 = plVar40[1];
    }
    else {
      pbVar23 = (byte *)(pbVar23 + 1);
    }
    lVar19 = lVar19 + -1;
    *(uint *)(param_1 + 0x44) = (uint)*pbVar23;
    if (lVar19 == 0) {
      iVar15 = lift_fcall((unsigned long)(plVar40[3]), param_1);
      if (iVar15 == 0) {
        return 0;
      }
      pbVar23 = (byte *)*plVar40;
      lVar19 = plVar40[1];
    }
    else {
      pbVar23 = (byte *)(pbVar23 + 1);
    }
    bVar4 = *pbVar23;
    lVar24 = *param_1;
    *(int *)((long)param_1 + 0x224) = (int)(uint)bVar4 >> 4;
    *(uint *)(param_1 + 0x45) = bVar4 & 0xf;
    *(undefined4 *)(lVar24 + 0x2c) = *(undefined4 *)((long)param_1 + 0x21c);
    *(int *)(lVar24 + 0x30) = (int)param_1[0x44];
    *(undefined4 *)(lVar24 + 0x34) = *(undefined4 *)((long)param_1 + 0x224);
    *(int *)(lVar24 + 0x38) = (int)param_1[0x45];
    *(undefined4 *)(lVar24 + 0x28) = 0x6b;
    lift_icall((void *)(lVar24 + 8), param_1,1);
    *(undefined4 *)(param_1[0x4d] + 0x20) = 0;
    if (uVar33 != 0) {
      *(int *)((long)param_1 + 0xac) = *(int *)((long)param_1 + 0xac) + 1;
    }
    *plVar40 = (long)(pbVar23 + 1);
    plVar40[1] = lVar19 + -1;
    *(undefined4 *)((long)param_1 + 0x23c) = 0;
    return 1;
  }
  goto joined_r0x009880b8;
}


static lift_fn_register lift_reg_FUN_0098755c(0x88755cUL, (void *)static_cast<undefined8 (*)(long *)>(&FUN_0098755c));
