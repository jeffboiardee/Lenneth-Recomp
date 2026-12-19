// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e5f6c @ 0x4e5f6c

void FUN_004e5f6c(undefined8 *param_1) LIFT_C_LABEL("FUN_004e5f6c");
void FUN_004e5f6c(undefined8 *param_1)

{
  undefined8 *puVar1;
  int iVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined2 uVar6;
  undefined *puVar7;
  undefined *puVar8;
  uint uVar9;
  undefined8 *puVar10;
  ulong uVar11;
  void *pvVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  undefined8 uVar17;
  float fVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  
  puVar10 = (undefined8 *)xpLibgpu_GetGuMemory(0x60);
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar17 = *param_1;
  uVar20 = param_1[3];
  uVar19 = param_1[2];
  puVar10[1] = (undefined8)(param_1[1]);
  *puVar10 = (undefined8)(uVar17);
  puVar10[3] = (undefined8)(uVar20);
  puVar10[2] = (undefined8)(uVar19);
  uVar17 = param_1[8];
  uVar20 = param_1[0xb];
  uVar19 = param_1[10];
  uVar22 = param_1[5];
  uVar21 = param_1[4];
  uVar24 = param_1[7];
  uVar23 = param_1[6];
  puVar10[9] = (undefined8)(param_1[9]);
  puVar10[8] = (undefined8)(uVar17);
  puVar10[0xb] = (undefined8)(uVar20);
  puVar10[10] = (undefined8)(uVar19);
  puVar10[5] = (undefined8)(uVar22);
  puVar10[4] = (undefined8)(uVar21);
  puVar10[7] = (undefined8)(uVar24);
  puVar10[6] = (undefined8)(uVar23);
  puVar1 = (undefined8 *)(puVar10 + 2);
  fVar18 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)puVar7 + 8));
  fVar18 = fVar18 / 480.0;
  puVar10[3] = (undefined8)(CONCAT44(lift_f32hi((uint64_t)(puVar10[3])) * fVar18,(float)puVar10[3] * fVar18));
  *(ulong *)((long)puVar10 + 0x2c) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar10 + 0x2c))) * fVar18,
                lift_f32lo(*(undefined8 *)((long)puVar10 + 0x2c)) * fVar18);
  puVar10[8] = (undefined8)(CONCAT44(lift_f32hi((uint64_t)(puVar10[8])) * fVar18,(float)puVar10[8] * fVar18));
  *(ulong *)((long)puVar10 + 0x54) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar10 + 0x54))) * fVar18,
                lift_f32lo(*(undefined8 *)((long)puVar10 + 0x54)) * fVar18);
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  uVar9 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x88), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  lift_icall((void *)(**(long **)puVar8 + 0x90), *(long **)puVar8,0);
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  if ((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x22] == '\0') {
    bVar3 = *(byte *)(puVar10 + 1);
    iVar2 = *(int *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x28);
    bVar4 = *(byte *)((long)puVar10 + 9);
    bVar5 = *(byte *)((long)puVar10 + 10);
    *(undefined4 *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x2c) = 0;
    uVar13 = iVar2 * (uint)bVar3;
    uVar14 = iVar2 * (uint)bVar4;
    if (uVar13 < 0x100) {
      uVar15 = 0;
    }
    else {
      uVar15 = uVar13 - 0xff;
      if (bVar3 < 0x81) {
        uVar15 = 0;
      }
      uVar13 = 0xff;
    }
    uVar16 = iVar2 * (uint)bVar5;
    if (0xff < uVar14) {
      if (0x80 < bVar4) {
        uVar15 = uVar15 | uVar14 * 0x100 - 0xff00;
      }
      uVar14 = 0xff;
    }
    if (0xff < uVar16) {
      if (0x80 < bVar5) {
        uVar15 = uVar15 | uVar16 * 0x10000 - 0xff0000;
      }
      uVar16 = 0xff;
    }
    *(uint *)(puVar7 + 0x2c) = uVar15;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar13 | uVar14 << 8 | uVar16 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(*(undefined2 *)(puVar7 + 0x24)), (uint)(0xff));
  pvVar12 = (void *)(ulong)*(uint *)puVar7;
  uVar11 = lift_icall((void *)(**(long **)puVar8 + 0x28), *(long **)puVar8,puVar7,*(undefined2 *)((long)puVar10 + 0xc),pvVar12,0,0,0,
                      0x100,0x100);
  subGuDrawArray(4,0x800102,4,pvVar12,puVar1);
  if ((((uVar11 & 1) != 0) && (*(short *)(puVar7 + 0x24) != 0)) && (puVar7[0x20] != '\0')) {
    uVar6 = *(undefined2 *)((long)puVar10 + 0xc);
    glEnable(0xbe2);
    glGetError();
    pvVar12 = (void *)(ulong)*(uint *)puVar7;
    lift_icall((void *)(**(long **)puVar8 + 0x28), *(long **)puVar8,puVar7,uVar6,pvVar12,1,0,0,0x100,0x100)
    ;
    uVar13 = (decltype(uVar13))lift_load(&DAT_00bf600c, 0, 8);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
    subGuDrawArray(4,0x800102,4,pvVar12,puVar1);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar13 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  if ((*(uint *)(puVar7 + 0x2c) != 0) && (*(short *)(puVar7 + 0x24) != 2)) {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(*(uint *)(puVar7 + 0x2c) | 0xff000000);
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0x302,1);
    glGetError();
    subGuDrawArray(4,0x800102,4,pvVar12,puVar1);
  }
                    /* WARNING: Could not recover jumptable at 0x004e6254. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar8 + 0x90), *(long **)puVar8,uVar9 & 1);
  return;
}


static lift_fn_register lift_reg_FUN_004e5f6c(0x3e5f6cUL, (void *)static_cast<void (*)(undefined8 *)>(&FUN_004e5f6c));
