#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004ebf38(undefined8 *param_1);
// PutDispDrawEnv @ 0x4ec528

/* xpLibgpu_PutDispDrawEnv(DISPENV*, DRAWENV*) */

void xpLibgpu_PutDispDrawEnv(DISPENV *param_1,DRAWENV *param_2)

{
  undefined8 *puVar1;
  undefined2 uVar2;
  undefined *puVar3;
  undefined1 uVar4;
  undefined8 uVar5;
  short sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  
  if (param_1 != (DISPENV *)0x0) {
    FUN_004ebf38((undefined8 *)((undefined8 *)param_1));  // NOTE: hand-fixed: x0 (DISPENV*) is passed through (bl at 0x3ec540)
  }
  if (param_2 != (DRAWENV *)0x0) {
    xpLibgpu_EndRender();
    puVar3 = (decltype(puVar3))lift_load(&PTR_g_Env_00bc0128, 0, 8);
    uVar5 = *(undefined8 *)param_2;
    uVar10 = *(undefined8 *)(((unsigned char *)param_2) + 0x18);
    uVar9 = *(undefined8 *)(((unsigned char *)param_2) + 0x10);
    uVar8 = *(undefined8 *)(((unsigned char *)param_2) + 0x28);
    uVar7 = *(undefined8 *)(((unsigned char *)param_2) + 0x20);
    puVar1 = (undefined8 *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x18);
    *(undefined8 *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x20) = *(undefined8 *)(((unsigned char *)param_2) + 8);
    *puVar1 = (undefined8)(uVar5);
    *(undefined8 *)(puVar3 + 0x40) = uVar8;
    *(undefined8 *)(puVar3 + 0x38) = uVar7;
    *(undefined8 *)(puVar3 + 0x30) = uVar10;
    *(undefined8 *)(puVar3 + 0x28) = uVar9;
    uVar11 = *(undefined8 *)(((unsigned char *)param_2) + 0x48);
    uVar10 = *(undefined8 *)(((unsigned char *)param_2) + 0x40);
    uVar7 = *(undefined8 *)(((unsigned char *)param_2) + 0x50);
    uVar5 = *(undefined8 *)(((unsigned char *)param_2) + 0x60);
    uVar9 = *(undefined8 *)(((unsigned char *)param_2) + 0x38);
    uVar8 = *(undefined8 *)(((unsigned char *)param_2) + 0x30);
    sVar6 = *(short *)(puVar3 + 0x1c);
    *(undefined8 *)(puVar3 + 0x70) = *(undefined8 *)(((unsigned char *)param_2) + 0x58);
    *(undefined8 *)(puVar3 + 0x68) = uVar7;
    *(undefined8 *)(puVar3 + 0x78) = uVar5;
    *(undefined8 *)(puVar3 + 0x60) = uVar11;
    *(undefined8 *)(puVar3 + 0x58) = uVar10;
    *(undefined8 *)(puVar3 + 0x50) = uVar9;
    *(undefined8 *)(puVar3 + 0x48) = uVar8;
    uVar2 = *(undefined2 *)(puVar3 + 0x1e);
    if (0x1ff < sVar6) {
      sVar6 = 0x200;
    }
    if (*(short *)param_2 <= *(short *)(((unsigned char *)param_2) + 8)) {
      *(short *)(puVar3 + 0x20) = *(short *)(((unsigned char *)param_2) + 8) - *(short *)param_2;
    }
    if (*(short *)(puVar3 + 0x1a) <= *(short *)(((unsigned char *)param_2) + 10)) {
      *(short *)(puVar3 + 0x22) = *(short *)(((unsigned char *)param_2) + 10) - *(short *)(((unsigned char *)param_2) + 2);
    }
    puVar3 = (decltype(puVar3))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
    *(undefined8 *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x12) = *(undefined8 *)(((unsigned char *)param_2) + 0xc);
    if ((((*(short *)(((unsigned char *)param_2) + 0xc) != 0) || (*(short *)(((unsigned char *)param_2) + 0xe) != 0)) ||
        (*(short *)(((unsigned char *)param_2) + 0x10) != 0)) || (uVar4 = 0, *(short *)(((unsigned char *)param_2) + 0x12) != 0)) {
      uVar4 = 1;
    }
    puVar3[0x1a] = uVar4;
    xpLibgpu_xpTPageSetXYACParam((uint)*(ushort *)(((unsigned char *)param_2) + 0x14));
    puVar3 = (decltype(puVar3))lift_load(&PTR_g_DispMan_00bc2b20, 0, 8);
    *(short *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 0x14) = sVar6;
    *(undefined2 *)(puVar3 + 0x16) = uVar2;
  }
  return;
}


static lift_fn_register lift_reg_xpLibgpu_PutDispDrawEnv(0x3ec528UL, (void *)static_cast<void (*)(DISPENV *, DRAWENV *)>(&xpLibgpu_PutDispDrawEnv));
