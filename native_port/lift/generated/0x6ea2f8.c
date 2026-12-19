#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LogoInit @ 0x6ea2f8

/* Title_LogoInit() */

extern "C" void Title_LogoInit(void)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined8 uVar5;
  PS1_RECT *pPVar6;
  PS1_RECT *pPVar7;
  uint *__ptr;
  uint *__ptr_00;
  void *pvVar8;
  CCommonMemory *self;
  undefined8 local_50;
  long local_48;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_pCM_00bc1c60, 0, 8);
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  uVar5 = (decltype(uVar5))CCommonMemory_comMemData(*(CCommonMemory **)lift_load(&PTR_pCM_00bc1c60, 0, 8));
  puVar3 = (decltype(puVar3))lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  pvVar8 = *(void **)lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  *(undefined8 *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) = uVar5;
  free(pvVar8);
  pvVar8 = calloc(1,320000);
  self = (CCommonMemory *)(*(CCommonMemory **)puVar2);
  *(void **)puVar3 = pvVar8;
  *(long *)(puVar3 + 8) = (long)pvVar8 + 160000;
  uVar5 = (decltype(uVar5))CCommonMemory_actionData(self,0);
  *(undefined8 *)lift_load(&PTR_pActionHead_00bc1d20, 0, 8) = uVar5;
  puVar2 = (decltype(puVar2))lift_load(&PTR_FldDB_00bc4348, 0, 8);
  FSetDefDrawEnv((DRAWENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + 0x18),0,0,0x18a,0xe0);
  FSetDefDispEnv((DISPENV *)puVar2,0,0xe0,0x18a,0xe0);
  puVar2[0x30] = 1;
  puVar2[0x33] = 0;
  *(undefined2 *)(puVar2 + 0x2e) = 0x101;
  *(undefined2 *)(puVar2 + 0x31) = 0;
  FSetDefDrawEnv((DRAWENV *)(puVar2 + 0x98),0,0xe0,0x18a,0xe0);
  FSetDefDispEnv((DISPENV *)(puVar2 + 0x80),0,0,0x18a,0xe0);
  *(undefined2 *)(puVar2 + 0xae) = 0x101;
  puVar2[0xb0] = 1;
  puVar2[0xb3] = 0;
  *(undefined2 *)(puVar2 + 0xb1) = 0;
  Title_vppspTitleSetUserRect(false);
  local_50 = (decltype(local_50))lift_load(&DAT_00a1ab78, 0, 8);
  pPVar6 = (PS1_RECT *)Title_vpPspTitleTransPosGet(0);
  pPVar7 = (PS1_RECT *)Title_vpPspTitleTransPosGet(1);
  __ptr = (uint *)(malloc((long)*(short *)(((unsigned char *)pPVar7) + 4) * (long)*(short *)(((unsigned char *)pPVar7) + 6) * 2));
  __ptr_00 = (uint *)(malloc((long)*(short *)(((unsigned char *)pPVar6) + 4) * (long)*(short *)(((unsigned char *)pPVar6) + 6) * 2));
  if ((__ptr != (uint *)0x0) && (__ptr_00 != (uint *)0x0)) {
    XpPs1VRam_storeImage2(pPVar7,__ptr);
    XpPs1VRam_storeImage2(pPVar6,__ptr_00);
    XpPs1VRam_clearImage2((PS1_RECT *)&local_50,'\0','\0','\0');
    XpPs1VRam_loadImage2(pPVar7,__ptr);
    XpPs1VRam_loadImage2(pPVar6,__ptr_00);
  }
  free(__ptr);
  free(__ptr_00);
  xpLibgpu_VSync(0);
  xpLibgpu_PutDispDrawEnv((VPSP_DISP_DRAW_ENV *)lift_load(&PTR_FldDB_00bc4348, 0, 8));
  xpLibgpu_VSync(0);
  Title_ActionBufferInit();
  InitControllData();
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_screen_height_00bc2198, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_TitleFlag_00bc1560, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_obi_00bc06b8, 0, 8);
  *(undefined4 *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) = 0;
  *puVar3 = 0;
  *(undefined4 *)puVar2 = 0;
  *(undefined4 *)puVar4 = 0xe0;
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_LogoInit(0x5ea2f8UL, (void *)static_cast<void (*)()>(&Title_LogoInit));
