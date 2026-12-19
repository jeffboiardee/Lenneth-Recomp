#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw_TexWindow @ 0x61c910

/* Draw_TexWindow(unsigned long*, short, short, short, short, unsigned char, unsigned char, unsigned
   char) */

void Draw_TexWindow(ulong *param_1,short param_2,short param_3,short param_4,short param_5,
                   uchar param_6,uchar param_7,uchar param_8)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  long lVar5;
  undefined *puVar6;
  ulong *puVar7;
  uint uVar8;
  uint uVar9;
  long lVar10;
  ulong *puVar11;
  ushort uVar12;
  DR_TWIN *pDVar13;
  ulong uVar14;
  ulong uVar15;
  ulong uVar16;
  ulong uVar17;
  ulong uVar18;
  undefined8 local_70;
  long local_68;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_bmem_00bc3850, 0, 8);
  lVar5 = tpidr_el0;
  local_68 = *(long *)(lVar5 + 0x28);
  lVar10 = *(long *)lift_load(&PTR_bmem_00bc3850, 0, 8);
  uVar8 = 0;
  if (-1 < param_2) {
    uVar8 = (uint)(ushort)param_2;
  }
  uVar3 = *(ushort *)(lVar10 + 0x195e);
  pDVar13 = (DR_TWIN *)(*(DR_TWIN **)(lVar10 + 0x568));
  uVar4 = *(ushort *)(lVar10 + 0x181c);
  uVar9 = (uint)(ushort)param_5;
  uVar12 = (param_2 & param_2 >> 0xf) + param_4;
  local_70 = 0;
  xpLibgpu_SetTexWindow(pDVar13,(PS1_RECT *)&local_70);
  *(ulong *)pDVar13 = *param_1 & 0xfffffffffffffffc | *(ulong *)pDVar13 & 3;
  *param_1 = (ulong)pDVar13 & 0xfffffffffffffffc | *param_1 & 3;
  *(long *)(*(long *)puVar6 + 0x568) = *(long *)(*(long *)puVar6 + 0x568) + 0x10;
  puVar7 = (ulong *)xpGetSPADAddress();
  iVar1 = uVar9 + (ushort)param_3;
  uVar2 = (int)(short)uVar12 + uVar8;
  if (0xfe < (short)uVar12) {
    uVar12 = 0xff;
  }
  *(uint *)(puVar7 + 2) = (uint)uVar4 << 0x10;
  *(uint *)((long)puVar7 + 0x14) = uVar2 | (uint)(ushort)param_3 << 0x10;
  *(uint *)(puVar7 + 1) = CONCAT12(param_8,CONCAT11(param_7,param_6)) | 0x2c000000;
  *(uint *)((long)puVar7 + 0xc) = uVar8 | (uint)(ushort)param_3 << 0x10;
  *(uint *)((long)puVar7 + 0x24) = iVar1 * 0x10000 | uVar2;
  if (0xfe < param_5) {
    uVar9 = 0xff;
  }
  *(uint *)(puVar7 + 3) = (int)(short)uVar12 | (uint)uVar3 << 0x10;
  *(uint *)((long)puVar7 + 0x1c) = uVar8 | iVar1 * 0x10000;
  uVar3 = (ushort)(uVar9 << 8);
  *puVar7 = *puVar7 | 3;
  *(ushort *)(puVar7 + 4) = uVar3;
  *(ushort *)(puVar7 + 5) = uVar3 | uVar12;
  uVar14 = *puVar7;
  uVar16 = puVar7[3];
  uVar15 = puVar7[2];
  uVar18 = puVar7[5];
  uVar17 = puVar7[4];
  puVar11 = (ulong *)(*(ulong **)(*(long *)puVar6 + 0x568));
  puVar11[1] = puVar7[1];
  *puVar11 = uVar14;
  puVar11[3] = uVar16;
  puVar11[2] = uVar15;
  puVar11[5] = uVar18;
  puVar11[4] = uVar17;
  **(ulong **)(*(long *)puVar6 + 0x568) =
       *param_1 & 0xfffffffffffffffc | **(ulong **)(*(long *)puVar6 + 0x568) & 3;
  *param_1 = *(ulong *)(*(long *)puVar6 + 0x568) & 0xfffffffffffffffc | *param_1 & 3;
  local_70 = (decltype(local_70))lift_load(&DAT_00a13448, 0, 8);
  lVar10 = *(long *)(*(long *)puVar6 + 0x568);
  pDVar13 = (DR_TWIN *)(lVar10 + 0x30);
  *(DR_TWIN **)(*(long *)puVar6 + 0x568) = pDVar13;
  xpLibgpu_SetTexWindow(pDVar13,(PS1_RECT *)&local_70);
  *(ulong *)(lVar10 + 0x30) = *param_1 & 0xfffffffffffffffc | *(ulong *)(lVar10 + 0x30) & 3;
  *param_1 = (ulong)pDVar13 & 0xfffffffffffffffc | *param_1 & 3;
  *(long *)(*(long *)puVar6 + 0x568) = *(long *)(*(long *)puVar6 + 0x568) + 0x10;
  if (*(long *)(lVar5 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Draw_TexWindow(0x51c910UL, (void *)static_cast<void (*)(ulong *, short, short, short, short, uchar, uchar, uchar)>(&Draw_TexWindow));
