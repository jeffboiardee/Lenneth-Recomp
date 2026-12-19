#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099abb4 @ 0x99abb4

uint FUN_0099abb4(long *param_1,byte *param_2) LIFT_C_LABEL("FUN_0099abb4");
uint FUN_0099abb4(long *param_1,byte *param_2)

{
  uint uVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  long lVar5;
  byte *pbVar6;
  undefined8 *puVar7;
  uint uVar8;
  ulong uVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  ulong uVar14;
  long *plVar15;
  
  lVar13 = param_1[0x4e];
  lVar11 = *(long *)(lVar13 + 0x20);
  uVar9 = (ulong)*(uint *)(lVar13 + 0x28);
  do {
    if (0x7fff < lVar11) {
      uVar14 = *(ulong *)(lVar13 + 0x18);
LAB_0099ac0c:
      bVar2 = *param_2;
      lVar5 = *(long *)((*(unsigned char **)&PTR_jpeg_aritab_00bc1958) + (long)(int)(bVar2 & 0x7f) * 8);
      lVar12 = lVar5 >> 0x10;
      lVar11 = lVar11 - lVar12;
      *(long *)(lVar13 + 0x20) = lVar11;
      lVar10 = lVar11 << (uVar9 & 0x3f);
      bVar3 = (byte)((ulong)lVar5 >> 8);
      if ((long)uVar14 < lVar10) {
        if (lVar11 < 0x8000) {
          if (lVar11 < lVar12) {
            *param_2 = bVar2 & 0x80 ^ (byte)lVar5;
            return (bVar2 ^ 0x80) >> 7;
          }
          *param_2 = bVar2 & 0x80 ^ bVar3;
          return (uint)(bVar2 >> 7);
        }
      }
      else {
        *(ulong *)(lVar13 + 0x18) = uVar14 - lVar10;
        if (lVar12 <= lVar11) {
          *(long *)(lVar13 + 0x20) = lVar12;
          *param_2 = bVar2 & 0x80 ^ (byte)lVar5;
          return (bVar2 ^ 0x80) >> 7;
        }
        *(long *)(lVar13 + 0x20) = lVar12;
        *param_2 = bVar2 & 0x80 ^ bVar3;
      }
      return (uint)(bVar2 >> 7);
    }
    uVar8 = (int)uVar9 - 1;
    *(uint *)(lVar13 + 0x28) = uVar8;
    if ((int)uVar8 < 0) {
      uVar14 = 0;
      if (*(int *)((long)param_1 + 0x23c) == 0) {
        plVar15 = (long *)param_1[5];
        lVar11 = plVar15[1];
        if (lVar11 == 0) {
          iVar4 = lift_fcall((unsigned long)(plVar15[3]), param_1);
          if (iVar4 == 0) {
            puVar7 = (undefined8 *)*param_1;
            *(undefined4 *)(puVar7 + 5) = 0x19;
            lift_fcall((unsigned long)(*puVar7), param_1);
            lVar11 = plVar15[1];
          }
          else {
            lVar11 = plVar15[1];
          }
        }
        pbVar6 = (byte *)*plVar15;
        plVar15[1] = lVar11 + -1;
        *plVar15 = (long)(pbVar6 + 1);
        bVar2 = *pbVar6;
        if (bVar2 == 0xff) {
          do {
            while( true ) {
              plVar15 = (long *)param_1[5];
              if (plVar15[1] == 0) break;
              pbVar6 = (byte *)*plVar15;
              plVar15[1] = plVar15[1] + -1;
              *plVar15 = (long)(pbVar6 + 1);
              bVar2 = *pbVar6;
              if (bVar2 != 0xff) goto LAB_0099ad7c;
            }
            iVar4 = lift_fcall((unsigned long)(plVar15[3]), param_1);
            if (iVar4 == 0) {
              puVar7 = (undefined8 *)*param_1;
              *(undefined4 *)(puVar7 + 5) = 0x19;
              lift_fcall((unsigned long)(*puVar7), param_1);
            }
            pbVar6 = (byte *)*plVar15;
            plVar15[1] = plVar15[1] + -1;
            *plVar15 = (long)(pbVar6 + 1);
            bVar2 = *pbVar6;
          } while (bVar2 == 0xff);
LAB_0099ad7c:
          uVar8 = *(uint *)(lVar13 + 0x28);
          uVar14 = 0xff;
          if (bVar2 != 0) {
            uVar14 = 0;
            *(uint *)((long)param_1 + 0x23c) = (uint)(ulong)bVar2;
          }
          goto LAB_0099ac80;
        }
        uVar1 = *(uint *)(lVar13 + 0x28);
        uVar14 = (ulong)bVar2 | *(long *)(lVar13 + 0x18) << 8;
        uVar8 = uVar1 + 8;
        *(ulong *)(lVar13 + 0x18) = uVar14;
        *(uint *)(lVar13 + 0x28) = uVar8;
      }
      else {
LAB_0099ac80:
        *(uint *)(lVar13 + 0x28) = uVar8 + 8;
        uVar14 = uVar14 | *(long *)(lVar13 + 0x18) << 8;
        *(ulong *)(lVar13 + 0x18) = uVar14;
        uVar1 = uVar8;
        uVar8 = uVar8 + 8;
      }
      if (-1 < (int)uVar8) {
        lVar11 = *(long *)(lVar13 + 0x20);
        goto LAB_0099abf8;
      }
      uVar1 = uVar1 + 9;
      uVar9 = (ulong)uVar1;
      *(uint *)(lVar13 + 0x28) = uVar1;
      if (uVar1 == 0) {
        lVar11 = 0x10000;
        *(undefined8 *)(lVar13 + 0x20) = 0x10000;
        goto LAB_0099ac0c;
      }
      lVar11 = *(long *)(lVar13 + 0x20);
    }
    else {
LAB_0099abf8:
      uVar9 = (ulong)uVar8;
    }
    lVar11 = lVar11 * 2;
    *(long *)(lVar13 + 0x20) = lVar11;
  } while( true );
}


static lift_fn_register lift_reg_FUN_0099abb4(0x89abb4UL, (void *)static_cast<uint (*)(long *, byte *)>(&FUN_0099abb4));
