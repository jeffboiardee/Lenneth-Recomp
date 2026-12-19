#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitEnvCampMode @ 0x6eccd4

/* Title_InitEnvCampMode() */

extern "C" void Title_InitEnvCampMode(void)

{
  int iVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined8 local_58;
  undefined8 uStack_50;
  long local_48;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_FldDB_00bc4348, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_screen_height_00bc2198, 0, 8);
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  FSetDefDrawEnv((DRAWENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + 0x18),0,0,0x18a,
                 *(int *)lift_load(&PTR_g_screen_height_00bc2198, 0, 8));
  FSetDefDispEnv((DISPENV *)puVar4,0,0xf0,0x18a,*(int *)puVar3);
  iVar1 = *(int *)puVar3;
  *(undefined2 *)(puVar4 + 0x2e) = 0x101;
  puVar4[0x30] = 1;
  FSetDefDrawEnv((DRAWENV *)(puVar4 + 0x98),0,0xf0,0x18a,iVar1);
  FSetDefDispEnv((DISPENV *)(puVar4 + 0x80),0,0,0x18a,*(int *)puVar3);
  *(undefined2 *)(puVar4 + 0xae) = 0x101;
  puVar4[0xb0] = 1;
  local_58 = 0x11001e000000000;
  uStack_50 = 0xe0018a00000000;
  xpLibgpu_EnableFlg(8);
  xpLibgpu_EnableFlg(4);
  xpLibgpu_OffScreenRectSet((PS1_RECT *)&uStack_50,(PS1_RECT *)&local_58);
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_InitEnvCampMode(0x5eccd4UL, (void *)static_cast<void (*)()>(&Title_InitEnvCampMode));
