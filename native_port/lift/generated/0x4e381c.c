#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e381c @ 0x4e381c

void FUN_004e381c(long param_1,void *param_2) LIFT_C_LABEL("FUN_004e381c");
void FUN_004e381c(long param_1,void *param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined *puVar7;
  undefined *puVar8;
  uint uVar9;
  ulong uVar10;
  void *pvVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  uVar9 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x88), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar5 = *(ushort *)(param_1 + 0x1a);
  *(ushort *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x24) = uVar5 >> 5 & 3;
  *(uint *)puVar7 = uVar5 >> 7 & 3;
  *(ushort *)(puVar7 + 6) = (uVar5 & 0xf) << 6;
  uVar12 = uVar5 >> 2 & 0x200 | (uVar5 >> 4 & 1) << 8;
  *(short *)(puVar7 + 8) = (short)uVar12;
  *(ushort *)(puVar7 + 4) = uVar5;
  *(ushort *)(puVar7 + 10) = (ushort)(uVar12 >> 4) | uVar5 & 0xf;
  puVar7[0x31] = (uVar5 & 0x3000) != 0;
  if ((uVar5 & 0x3000) != 0) {
    lift_icall((void *)(**(long **)puVar8 + 0x90), *(long **)puVar8,0);
  }
  if (puVar7[0x22] == '\0') {
    bVar2 = *(byte *)(param_1 + 8);
    iVar1 = *(int *)(puVar7 + 0x28);
    bVar3 = *(byte *)(param_1 + 9);
    bVar4 = *(byte *)(param_1 + 10);
    *(undefined4 *)(puVar7 + 0x2c) = 0;
    uVar12 = iVar1 * (uint)bVar2;
    uVar13 = iVar1 * (uint)bVar3;
    if (uVar12 < 0x100) {
      uVar14 = 0;
    }
    else {
      uVar14 = uVar12 - 0xff;
      if (bVar2 < 0x81) {
        uVar14 = 0;
      }
      uVar12 = 0xff;
    }
    uVar15 = iVar1 * (uint)bVar4;
    if (0xff < uVar13) {
      if (0x80 < bVar3) {
        uVar14 = uVar14 | uVar13 * 0x100 - 0xff00;
      }
      uVar13 = 0xff;
    }
    if (0xff < uVar15) {
      if (0x80 < bVar4) {
        uVar14 = uVar14 | uVar15 * 0x10000 - 0xff0000;
      }
      uVar15 = 0xff;
    }
    *(uint *)(puVar7 + 0x2c) = uVar14;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar12 | uVar13 << 8 | uVar15 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(*(undefined2 *)(puVar7 + 0x24)), (uint)(0xff));
  pvVar11 = (void *)(ulong)*(uint *)puVar7;
  uVar10 = lift_icall((void *)(**(long **)puVar8 + 0x28), *(long **)puVar8,puVar7,*(undefined2 *)(param_1 + 0x12),pvVar11,0,0,0,0x100,
                      0x100);
  subGuDrawArray(4,0x800102,4,pvVar11,param_2);
  if ((((uVar10 & 1) != 0) && (*(short *)(puVar7 + 0x24) != 0)) && (puVar7[0x20] != '\0')) {
    uVar6 = *(undefined2 *)(param_1 + 0x12);
    glEnable(0xbe2);
    glGetError();
    pvVar11 = (void *)(ulong)*(uint *)puVar7;
    lift_icall((void *)(**(long **)puVar8 + 0x28), *(long **)puVar8,puVar7,uVar6,pvVar11,1,0,0,0x100,0x100)
    ;
    uVar12 = (decltype(uVar12))lift_load(&DAT_00bf600c, 0, 8);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
    subGuDrawArray(4,0x800102,4,pvVar11,param_2);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar12 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  if ((*(uint *)(puVar7 + 0x2c) != 0) && (*(short *)(puVar7 + 0x24) != 2)) {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(*(uint *)(puVar7 + 0x2c) | 0xff000000);
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0x302,1);
    glGetError();
    subGuDrawArray(4,0x800102,4,pvVar11,param_2);
  }
                    /* WARNING: Could not recover jumptable at 0x004e3ae8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar8 + 0x90), *(long **)puVar8,uVar9 & 1);
  return;
}


static lift_fn_register lift_reg_FUN_004e381c(0x3e381cUL, (void *)static_cast<void (*)(long, void *)>(&FUN_004e381c));
