#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e3ef4 @ 0x4e3ef4

void FUN_004e3ef4(long param_1,void *param_2) LIFT_C_LABEL("FUN_004e3ef4");
void FUN_004e3ef4(long param_1,void *param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  uint uVar8;
  ulong uVar9;
  void *pvVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  uVar8 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x88), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  lift_icall((void *)(**(long **)puVar7 + 0x90), *(long **)puVar7,0);
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  if ((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x22] == '\0') {
    bVar2 = *(byte *)(param_1 + 8);
    iVar1 = *(int *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x28);
    bVar3 = *(byte *)(param_1 + 9);
    bVar4 = *(byte *)(param_1 + 10);
    *(undefined4 *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x2c) = 0;
    uVar11 = iVar1 * (uint)bVar2;
    uVar12 = iVar1 * (uint)bVar3;
    if (uVar11 < 0x100) {
      uVar13 = 0;
    }
    else {
      uVar13 = uVar11 - 0xff;
      if (bVar2 < 0x81) {
        uVar13 = 0;
      }
      uVar11 = 0xff;
    }
    uVar14 = iVar1 * (uint)bVar4;
    if (0xff < uVar12) {
      if (0x80 < bVar3) {
        uVar13 = uVar13 | uVar12 * 0x100 - 0xff00;
      }
      uVar12 = 0xff;
    }
    if (0xff < uVar14) {
      if (0x80 < bVar4) {
        uVar13 = uVar13 | uVar14 * 0x10000 - 0xff0000;
      }
      uVar14 = 0xff;
    }
    *(uint *)(puVar6 + 0x2c) = uVar13;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar11 | uVar12 << 8 | uVar14 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(*(undefined2 *)(puVar6 + 0x24)), (uint)(*(undefined1 *)(param_1 + 0xd)));
  pvVar10 = (void *)(ulong)*(uint *)puVar6;
  uVar9 = lift_icall((void *)(**(long **)puVar7 + 0x28), *(long **)puVar7,puVar6,*(undefined2 *)(param_1 + 0xe),pvVar10,0,0,0,0x100,
                     0x100);
  subGuDrawArray(6,0x800102,2,pvVar10,param_2);
  if ((((uVar9 & 1) != 0) && (*(short *)(puVar6 + 0x24) != 0)) && (puVar6[0x20] != '\0')) {
    uVar5 = *(undefined2 *)(param_1 + 0xe);
    glEnable(0xbe2);
    glGetError();
    pvVar10 = (void *)(ulong)*(uint *)puVar6;
    lift_icall((void *)(**(long **)puVar7 + 0x28), *(long **)puVar7,puVar6,uVar5,pvVar10,1,0,0,0x100,0x100)
    ;
    uVar11 = (decltype(uVar11))lift_load(&DAT_00bf600c, 0, 8);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
    subGuDrawArray(6,0x800102,2,pvVar10,param_2);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar11 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  if ((*(uint *)(puVar6 + 0x2c) != 0) && (*(short *)(puVar6 + 0x24) != 2)) {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(*(uint *)(puVar6 + 0x2c) | 0xff000000);
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0x302,1);
    glGetError();
    subGuDrawArray(6,0x800102,2,pvVar10,param_2);
  }
                    /* WARNING: Could not recover jumptable at 0x004e416c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar7 + 0x90), *(long **)puVar7,uVar8 & 1);
  return;
}


static lift_fn_register lift_reg_FUN_004e3ef4(0x3e3ef4UL, (void *)static_cast<void (*)(long, void *)>(&FUN_004e3ef4));
