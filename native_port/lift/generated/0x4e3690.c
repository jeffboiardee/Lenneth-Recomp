#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e3690 @ 0x4e3690

void FUN_004e3690(long param_1,void *param_2) LIFT_C_LABEL("FUN_004e3690");
void FUN_004e3690(long param_1,void *param_2)

{
  uint uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined *puVar5;
  undefined *puVar6;
  ulong uVar7;
  void *pvVar8;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar2 = *(ushort *)(param_1 + 0x1e);
  *(uint *)lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8) = uVar2 >> 7 & 3;
  *(ushort *)(puVar5 + 6) = (uVar2 & 0xf) << 6;
  uVar1 = uVar2 >> 2 & 0x200 | (uVar2 >> 4 & 1) << 8;
  puVar5[0x31] = (uVar2 & 0x3000) != 0;
  *(ushort *)(puVar5 + 4) = uVar2;
  uVar4 = uVar2 >> 5 & 3;
  *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  *(ushort *)(puVar5 + 0x24) = uVar4;
  *(short *)(puVar5 + 8) = (short)uVar1;
  *(ushort *)(puVar5 + 10) = (ushort)(uVar1 >> 4) | uVar2 & 0xf;
  FUN_004e6258((undefined8)(uVar4), (uint)(0xff));
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  pvVar8 = (void *)(ulong)*(uint *)puVar5;
  uVar7 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x28), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),puVar5,*(undefined2 *)(param_1 + 0x12),
                     pvVar8,0,0,0,0x100,0x100);
  subGuDrawArray(3,0x80011e,3,pvVar8,param_2);
  if ((((uVar7 & 1) != 0) && (*(short *)(puVar5 + 0x24) != 0)) && (puVar5[0x20] != '\0')) {
    uVar3 = *(undefined2 *)(param_1 + 0x12);
    glEnable(0xbe2);
    glGetError();
    pvVar8 = (void *)(ulong)*(uint *)puVar5;
    lift_icall((void *)(**(long **)puVar6 + 0x28), *(long **)puVar6,puVar5,uVar3,pvVar8,1,0,0,0x100,0x100);
    uVar1 = (decltype(uVar1))lift_load(&DAT_00bf600c, 0, 8);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
    subGuDrawArray(3,0x80011e,3,pvVar8,param_2);
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar1 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  return;
}


static lift_fn_register lift_reg_FUN_004e3690(0x3e3690UL, (void *)static_cast<void (*)(long, void *)>(&FUN_004e3690));
