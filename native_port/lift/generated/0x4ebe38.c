#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004ebf38(undefined8 *param_1);
// PutDispDrawEnv @ 0x4ebe38

/* xpLibgpu_PutDispDrawEnv(VPSP_DISP_DRAW_ENV*) */

void xpLibgpu_PutDispDrawEnv(VPSP_DISP_DRAW_ENV *param_1)

{
  undefined8 *puVar1;
  undefined2 uVar2;
  undefined *puVar3;
  undefined1 uVar4;
  ulong uVar5;
  short sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  
  FUN_004ebf38((undefined8 *)((undefined8 *)param_1));  // NOTE: hand-fixed: x0 is passed through (bl at 0x3ebe4c)
  xpLibgpu_EndRender();
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_Env_00bc0128, 0, 8);
  uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
  uVar9 = *(undefined8 *)(((unsigned char *)param_1) + 0x40);
  uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
  uVar11 = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
  uVar10 = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
  puVar1 = (undefined8 *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x18);
  *(undefined8 *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x20) = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
  *puVar1 = (undefined8)(uVar7);
  *(undefined8 *)(puVar3 + 0x40) = uVar9;
  *(undefined8 *)(puVar3 + 0x38) = uVar8;
  *(undefined8 *)(puVar3 + 0x30) = uVar11;
  *(undefined8 *)(puVar3 + 0x28) = uVar10;
  uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 0x50);
  uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x48);
  uVar10 = *(undefined8 *)(((unsigned char *)param_1) + 0x70);
  uVar9 = *(undefined8 *)(((unsigned char *)param_1) + 0x68);
  uVar12 = *(undefined8 *)(((unsigned char *)param_1) + 0x60);
  uVar11 = *(undefined8 *)(((unsigned char *)param_1) + 0x58);
  sVar6 = *(short *)(puVar3 + 0x1c);
  *(undefined8 *)(puVar3 + 0x78) = *(undefined8 *)(((unsigned char *)param_1) + 0x78);
  *(undefined8 *)(puVar3 + 0x70) = uVar10;
  *(undefined8 *)(puVar3 + 0x68) = uVar9;
  *(undefined8 *)(puVar3 + 0x60) = uVar12;
  *(undefined8 *)(puVar3 + 0x58) = uVar11;
  *(undefined8 *)(puVar3 + 0x50) = uVar8;
  *(undefined8 *)(puVar3 + 0x48) = uVar7;
  uVar2 = *(undefined2 *)(puVar3 + 0x1e);
  if (0x1ff < sVar6) {
    sVar6 = 0x200;
  }
  if (*(short *)(((unsigned char *)param_1) + 0x18) <= *(short *)(((unsigned char *)param_1) + 0x20)) {
    *(short *)(puVar3 + 0x20) = *(short *)(((unsigned char *)param_1) + 0x20) - *(short *)(((unsigned char *)param_1) + 0x18);
  }
  if (*(short *)(puVar3 + 0x1a) <= *(short *)(((unsigned char *)param_1) + 0x22)) {
    *(short *)(puVar3 + 0x22) = *(short *)(((unsigned char *)param_1) + 0x22) - *(short *)(((unsigned char *)param_1) + 0x1a);
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar5 = *(ulong *)(((unsigned char *)param_1) + 0x24);
  *(ulong *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x12) = uVar5;
  if (((((uVar5 & 0xffff) != 0) || (*(short *)(((unsigned char *)param_1) + 0x26) != 0)) ||
      (*(short *)(((unsigned char *)param_1) + 0x28) != 0)) || (uVar4 = 0, *(short *)(((unsigned char *)param_1) + 0x2a) != 0)) {
    uVar4 = 1;
  }
  puVar3[0x1a] = uVar4;
  xpLibgpu_xpTPageSetXYACParam((uint)*(ushort *)(((unsigned char *)param_1) + 0x2c));
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_DispMan_00bc2b20, 0, 8);
  *(undefined2 *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 0x16) = uVar2;
  *(short *)(puVar3 + 0x14) = sVar6;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_PutDispDrawEnv(0x3ebe38UL, (void *)static_cast<void (*)(VPSP_DISP_DRAW_ENV *)>(&xpLibgpu_PutDispDrawEnv));
