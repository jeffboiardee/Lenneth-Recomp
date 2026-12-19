#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e33f0 @ 0x4e33f0

void FUN_004e33f0(long param_1,void *param_2) LIFT_C_LABEL("FUN_004e33f0");
void FUN_004e33f0(long param_1,void *param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined *puVar8;
  undefined *puVar9;
  ulong uVar10;
  void *pvVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar5 = *(ushort *)(param_1 + 0x1a);
  *(uint *)lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8) = uVar5 >> 7 & 3;
  *(ushort *)(puVar8 + 6) = (uVar5 & 0xf) << 6;
  uVar13 = uVar5 >> 2 & 0x200 | (uVar5 >> 4 & 1) << 8;
  puVar8[0x31] = (uVar5 & 0x3000) != 0;
  *(ushort *)(puVar8 + 4) = uVar5;
  uVar7 = uVar5 >> 5 & 3;
  *(ushort *)(puVar8 + 0x24) = uVar7;
  *(short *)(puVar8 + 8) = (short)uVar13;
  *(ushort *)(puVar8 + 10) = (ushort)(uVar13 >> 4) | uVar5 & 0xf;
  if (puVar8[0x22] == '\0') {
    bVar2 = *(byte *)(param_1 + 8);
    iVar1 = *(int *)(puVar8 + 0x28);
    bVar3 = *(byte *)(param_1 + 9);
    bVar4 = *(byte *)(param_1 + 10);
    *(undefined4 *)(puVar8 + 0x2c) = 0;
    uVar13 = iVar1 * (uint)bVar2;
    uVar12 = iVar1 * (uint)bVar3;
    if (uVar13 < 0x100) {
      uVar14 = 0;
    }
    else {
      uVar14 = uVar13 - 0xff;
      if (bVar2 < 0x81) {
        uVar14 = 0;
      }
      uVar13 = 0xff;
    }
    uVar15 = iVar1 * (uint)bVar4;
    if (0xff < uVar12) {
      if (0x80 < bVar3) {
        uVar14 = uVar14 | uVar12 * 0x100 - 0xff00;
      }
      uVar12 = 0xff;
    }
    if (0xff < uVar15) {
      if (0x80 < bVar4) {
        uVar14 = uVar14 | uVar15 * 0x10000 - 0xff0000;
      }
      uVar15 = 0xff;
    }
    *(uint *)(puVar8 + 0x2c) = uVar14;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar13 | uVar12 << 8 | uVar15 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(uVar7), (uint)(0xff));
  puVar9 = (decltype(puVar9))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  pvVar11 = (void *)(ulong)*(uint *)puVar8;
  uVar10 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x28), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),puVar8,*(undefined2 *)(param_1 + 0x12),
                      pvVar11,0,0,0,0x100,0x100);
  subGuDrawArray(3,0x800102,3,pvVar11,param_2);
  if ((((uVar10 & 1) != 0) && (*(short *)(puVar8 + 0x24) != 0)) && (puVar8[0x20] != '\0')) {
    uVar6 = *(undefined2 *)(param_1 + 0x12);
    glEnable(0xbe2);
    glGetError();
    pvVar11 = (void *)(ulong)*(uint *)puVar8;
    lift_icall((void *)(**(long **)puVar9 + 0x28), *(long **)puVar9,puVar8,uVar6,pvVar11,1,0,0,0x100,0x100)
    ;
    uVar13 = (decltype(uVar13))lift_load(&DAT_00bf600c, 0, 8);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
    subGuDrawArray(3,0x800102,3,pvVar11,param_2);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar13 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  if ((*(uint *)(puVar8 + 0x2c) == 0) || (*(short *)(puVar8 + 0x24) == 2)) {
    return;
  }
  *(uint32_t *)&DAT_00bf600c = (uint32_t)(*(uint *)(puVar8 + 0x2c) | 0xff000000);
  glBlendEquation(0x8006);
  glGetError();
  glBlendFunc(0x302,1);
  glGetError();
  subGuDrawArray(3,0x800102,3,pvVar11,param_2);
  return;
}


static lift_fn_register lift_reg_FUN_004e33f0(0x3e33f0UL, (void *)static_cast<void (*)(long, void *)>(&FUN_004e33f0));
