#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SystemCharOutMain @ 0x504e1c

/* SystemCharOutMain(windowdata_tag*) */

void SystemCharOutMain(windowdata_tag *param_1)

{
  uint uVar1;
  unsigned char wVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  ulong *puVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  ulong uVar16;
  uint uVar17;
  ulong *puVar18;
  ushort *puVar19;
  ulong uVar20;
  ulong uVar21;
  ulong uVar22;
  ulong uVar23;
  
  puVar7 = (decltype(puVar7))lift_load(&PTR_AllCount_00bc50f8, 0, 8);
  uVar16 = (ulong)(byte)((unsigned char *)param_1)[1];
  uVar17 = *(uint *)(((unsigned char *)param_1) + 4);
  uVar12 = (int)*(short *)(((unsigned char *)param_1) + 0xc) + (int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + uVar16 * 4)
  ;
  iVar14 = (int)*(short *)(((unsigned char *)param_1) + 0xe) +
           (int)*(short *)((long)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + uVar16 * 4) + 2);
  uVar1 = *(ushort *)lift_load(&PTR_AllCount_00bc50f8, 0, 8) & 0x3f;
  if ((int)uVar17 < 4) goto LAB_00504e78;
  uVar15 = (uint)(byte)((unsigned char *)param_1)[1];
  if (uVar17 == 5) {
LAB_00505238:
    if ((uVar1 < 0x20) && (*(short *)(((unsigned char *)param_1) + 0x10) != 0)) {
      SystemCharOut(9,uVar12,iVar14 + 2,uVar15);
      iVar14 = iVar14 + -3;
      goto LAB_00505264;
    }
    uVar17 = 8;
    goto LAB_00505288;
  }
  if (uVar17 == 4) {
LAB_00504eac:
    if ((0x1f < uVar1) || (*(short *)(((unsigned char *)param_1) + 0x10) == 0)) {
      uVar17 = 6;
LAB_00505288:
      SystemCharOut(uVar17,uVar12,iVar14,(int)uVar16);
      return;
    }
    SystemCharOut(7,uVar12,iVar14 + 2,uVar15);
    uVar12 = uVar12 - 2;
    iVar14 = iVar14 + -4;
    goto LAB_00505264;
  }
  if ((uVar17 & 0xfffffffc) == 0x28) {
    if ((0x1f < uVar1) || (*(short *)(((unsigned char *)param_1) + 0x10) == 0)) goto LAB_00505288;
    uVar17 = uVar17 + 4;
LAB_00504efc:
    iVar13 = iVar14 + 2;
  }
  else {
    if ((int)uVar17 < 0xd) {
      switch(uVar17) {
      case 6:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x508);
        break;
      case 7:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x50a);
        break;
      case 8:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x50c);
        break;
      case 9:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x50e);
        break;
      case 10:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x510);
        break;
      case 0xb:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x512);
        break;
      case 0xc:
        puVar19 = (ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x514);
        break;
      default:
        goto switchD_00504f48_default;
      }
      uVar3 = *puVar19;
      if ((uVar3 & 0xf0) != 0) {
        uVar17 = uVar3 >> 6 & 1;
        if ((uVar3 & 0x80) != 0) {
          uVar17 = 2;
        }
        if ((uVar3 & 0x10) != 0) {
          uVar17 = 3;
        }
LAB_00504e78:
        MARUButtonProcess(param_1,uVar17,uVar1,uVar12,iVar14);
        return;
      }
      if ((uVar3 >> 0xb & 1) != 0) goto LAB_00504eac;
      if ((uVar3 >> 8 & 1) != 0) goto LAB_00505238;
      if ((uVar3 & 0xf) == 0) {
switchD_00504f48_default:
        iVar14 = iVar14 + 2;
        uVar17 = 0xb;
        goto LAB_00505288;
      }
      uVar17 = (int)((uint)uVar3 << 0x1d) >> 0x1f & 0x28;
      if ((uVar3 & 1) != 0) {
        uVar17 = 0x2a;
      }
      if ((uVar3 & 8) != 0) {
        uVar17 = 0x29;
      }
      if ((uVar3 & 2) != 0) {
        uVar17 = 0x2b;
      }
      if ((0x1f < uVar1) || (*(short *)(((unsigned char *)param_1) + 0x10) == 0)) goto LAB_00505288;
      uVar17 = uVar17 | 4;
      goto LAB_00504efc;
    }
    if (uVar17 == 0x19) {
      SystemCharOut(0x19,uVar12,iVar14,uVar15);
      uVar17 = *(uint *)(((unsigned char *)param_1) + 4);
    }
    else if (uVar17 == 0x17) {
      SystemCharOut(0x17,uVar12,iVar14,uVar15);
      SystemCharOut(0x18,uVar12 + 0xfc,iVar14,(uint)(byte)((unsigned char *)param_1)[1]);
      puVar11 = (ulong *)xpGetSPADAddress();
      sVar4 = (short)uVar12 + 0x10;
      sVar5 = (short)uVar12 + 0x100;
      sVar6 = (short)iVar14;
      *(short *)((long)puVar11 + 0xe) = sVar6;
      *(short *)((long)puVar11 + 0x16) = sVar6;
      *(undefined4 *)(puVar11 + 1) = 0x2c808080;
      *(short *)((long)puVar11 + 0xc) = sVar4;
      *(short *)((long)puVar11 + 0x1c) = sVar4;
      *(short *)((long)puVar11 + 0x14) = sVar5;
      *(short *)((long)puVar11 + 0x24) = sVar5;
      puVar8 = (decltype(puVar8))lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8);
      *(short *)((long)puVar11 + 0x1e) = sVar6 + 0x10;
      *(short *)((long)puVar11 + 0x26) = sVar6 + 0x10;
      puVar10 = (decltype(puVar10))lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
      *(undefined4 *)(puVar11 + 2) = 0x7fc4c03c;
      puVar7 = (decltype(puVar7))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
      *(undefined2 *)(puVar11 + 3) = 0xc040;
      puVar9 = (decltype(puVar9))lift_load(&PTR_obi_00bc06b8, 0, 8);
      *(undefined2 *)(puVar11 + 4) = 0xd03c;
      *(undefined2 *)(puVar11 + 5) = 0xd040;
      *puVar11 = *puVar11 | 3;
      uVar23 = puVar11[4];
      *(ushort *)((long)puVar11 + 0x1a) =
           (ushort)(*(uint *)puVar10 >> 4) & 0x10 | (ushort)(*(uint *)puVar8 >> 6) & 0xf;
      puVar18 = (ulong *)(*(ulong **)puVar7);
      uVar20 = puVar11[1];
      uVar16 = *puVar11;
      uVar22 = puVar11[3];
      uVar21 = puVar11[2];
      puVar18[5] = puVar11[5];
      puVar18[4] = uVar23;
      puVar18[1] = uVar20;
      *puVar18 = uVar16;
      puVar18[3] = uVar22;
      puVar18[2] = uVar21;
      puVar8 = (decltype(puVar8))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
      **(ulong **)puVar7 =
           *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + ((ulong)(byte)((unsigned char *)param_1)[1] << 6 | 0x38) + (long)*(int *)puVar9 * 0xa00) &
           0xfffffffffffffffc | **(ulong **)puVar7 & 3;
      iVar14 = *(int *)puVar9;
      uVar21 = *(ulong *)puVar7;
      uVar16 = (ulong)(byte)((unsigned char *)param_1)[1] << 6 | 0x38;
      uVar20 = *(ulong *)(puVar8 + uVar16 + (long)iVar14 * 0xa00);
      *(ulong *)puVar7 = uVar21 + 0x30;
      *(ulong *)(puVar8 + uVar16 + (long)iVar14 * 0xa00) = uVar21 & 0xfffffffffffffffc | uVar20 & 3;
      return;
    }
    if (3 < uVar17 - 0x1a) {
      if (((0x16 < uVar17) || ((1 << (ulong)(uVar17 & 0x1f) & 0x602000U) == 0)) &&
         (3 < uVar17 - 0x1e)) {
        uVar1 = uVar17 - 0xf;
        if (uVar1 < 6) {
          wVar2 = ((unsigned char *)param_1)[1];
          puVar11 = (ulong *)xpGetSPADAddress();
          *(undefined4 *)(puVar11 + 1) = 0x64808080;
          *(uint *)((long)puVar11 + 0xc) = uVar12 & 0xffff | iVar14 * 0x10000;
          *(undefined4 *)((long)puVar11 + 0x14) = 0xc0014;
          *puVar11 = *puVar11 | 3;
          puVar9 = (decltype(puVar9))lift_load(&PTR_obi_00bc06b8, 0, 8);
          puVar8 = (decltype(puVar8))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
          *(uint *)(puVar11 + 2) = (*(ushort *)puVar7 >> 3 & 3) * 0xc00 | uVar1 * 0x14 | 0x8000;
          *(ushort *)((long)puVar11 + 0x12) = (ushort)uVar1 | 0x7f80;
          puVar18 = (ulong *)(*(ulong **)puVar8);
          uVar20 = puVar11[1];
          uVar16 = *puVar11;
          puVar18[2] = puVar11[2];
          puVar18[1] = uVar20;
          *puVar18 = uVar16;
          puVar7 = (decltype(puVar7))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
          uVar16 = (ulong)(byte)wVar2 << 6 | 0x38;
          **(ulong **)puVar8 =
               *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + uVar16 + (long)*(int *)puVar9 * 0xa00) &
               0xfffffffffffffffc | **(ulong **)puVar8 & 3;
          iVar13 = *(int *)puVar9;
          uVar20 = *(ulong *)puVar8;
          *(ulong *)(puVar7 + uVar16 + (long)iVar13 * 0xa00) =
               uVar20 & 0xfffffffffffffffc | *(ulong *)(puVar7 + uVar16 + (long)iVar13 * 0xa00) & 3;
          puVar9 = (decltype(puVar9))lift_load(&PTR_SYSTEMCHAR2_TEX_Y_00bc4d60, 0, 8);
          puVar11 = (ulong *)(uVar20 + 0x30);
          *puVar11 = *puVar11 & 0xfffffffffffffffc | 1;
          *(uint *)(uVar20 + 0x38) =
               *(uint *)puVar9 >> 4 & 0x10 | *(uint *)lift_load(&PTR_SYSTEMCHAR2_TEX_X_00bc5d20, 0, 8) >> 6 & 0xf |
               0xe1000200;
          *puVar11 = *(ulong *)(puVar7 + uVar16 + (long)iVar13 * 0xa00) & 0xfffffffffffffffc | 1;
          uVar21 = *(ulong *)(puVar7 + uVar16 + (long)iVar13 * 0xa00);
          *(ulong *)puVar8 = uVar20 + 0x40;
          *(ulong *)(puVar7 + uVar16 + (long)iVar13 * 0xa00) =
               (ulong)puVar11 & 0xfffffffffffffffc | uVar21 & 3;
          uVar17 = *(uint *)(((unsigned char *)param_1) + 4);
        }
        if (uVar17 - 0x30 < 0x1e) {
          SystemItemOut(uVar17,uVar12,iVar14,(uint)(byte)((unsigned char *)param_1)[1]);
          return;
        }
        return;
      }
LAB_0050512c:
      uVar16 = (ulong)(byte)((unsigned char *)param_1)[1];
      goto LAB_00505288;
    }
    if (*(short *)(((unsigned char *)param_1) + 0x10) == 0) goto LAB_0050512c;
    uVar16 = (ulong)(byte)((unsigned char *)param_1)[1];
    if (0x1f < uVar1) {
      uVar17 = 0x19;
      goto LAB_00505288;
    }
    iVar13 = iVar14;
  }
  SystemCharOut(uVar17,uVar12,iVar13,(int)uVar16);
LAB_00505264:
  ButtonPushEffect(param_1,uVar12,iVar14,uVar1);
  return;
}


static lift_fn_register lift_reg_SystemCharOutMain(0x404e1cUL, (void *)static_cast<void (*)(windowdata_tag *)>(&SystemCharOutMain));
