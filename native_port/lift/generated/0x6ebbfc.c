#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleInit @ 0x6ebbfc

/* Title_TitleInit() */

void __thiscall Title_TitleInit(Title *self)

{
  uint uVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  CCommonMemory *pCVar5;
  undefined8 uVar6;
  long lVar7;
  Title *this_00;
  void *pvVar8;
  undefined8 local_250;
  undefined2 local_248;
  undefined8 local_246;
  undefined8 uStack_23e;
  undefined8 local_236;
  undefined8 uStack_22e;
  undefined8 local_226;
  undefined8 uStack_21e;
  undefined8 local_216;
  undefined8 uStack_20e;
  undefined8 local_206;
  undefined8 uStack_1fe;
  undefined8 local_1f6;
  undefined8 uStack_1ee;
  undefined8 local_1e6;
  undefined8 uStack_1de;
  undefined8 local_1d6;
  undefined8 uStack_1ce;
  undefined8 local_1c6;
  undefined8 uStack_1be;
  undefined8 local_1b6;
  undefined8 uStack_1ae;
  undefined8 local_1a6;
  undefined8 uStack_19e;
  undefined8 local_196;
  undefined8 uStack_18e;
  undefined8 local_186;
  undefined8 uStack_17e;
  undefined8 local_176;
  undefined8 uStack_16e;
  undefined8 local_166;
  undefined8 uStack_15e;
  undefined8 local_156;
  undefined8 uStack_14e;
  undefined8 local_146;
  undefined8 uStack_13e;
  undefined8 local_136;
  undefined8 uStack_12e;
  undefined8 local_126;
  undefined8 uStack_11e;
  undefined8 local_116;
  undefined8 uStack_10e;
  undefined8 local_106;
  undefined8 uStack_fe;
  undefined8 local_f6;
  undefined8 uStack_ee;
  undefined8 local_e6;
  undefined8 uStack_de;
  undefined8 local_d6;
  undefined8 uStack_ce;
  undefined8 local_c6;
  undefined8 uStack_be;
  undefined8 local_b6;
  undefined8 uStack_ae;
  undefined8 local_a6;
  undefined8 uStack_9e;
  undefined8 local_96;
  undefined8 uStack_8e;
  undefined8 local_86;
  undefined8 uStack_7e;
  undefined8 local_76;
  undefined8 uStack_6e;
  undefined8 local_66;
  undefined2 uStack_58;
  undefined8 uStack_50;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  *(undefined4 *)lift_load(&PTR_g_screen_width_00bc5220, 0, 8) = 0x18a;
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_screen_height_00bc2198, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_pCM_00bc1c60, 0, 8);
  pCVar5 = (CCommonMemory *)(*(CCommonMemory **)lift_load(&PTR_pCM_00bc1c60, 0, 8));
  *(undefined4 *)lift_load(&PTR_g_screen_height_00bc2198, 0, 8) = 0xe0;
  uVar6 = (decltype(uVar6))CCommonMemory_actionData(pCVar5,0);
  pCVar5 = (CCommonMemory *)(*(CCommonMemory **)puVar3);
  *(undefined8 *)lift_load(&PTR_pActionHead_00bc1d20, 0, 8) = uVar6;
  lVar7 = (decltype(lVar7))CCommonMemory_getScenarioBuffer(pCVar5);
  pCVar5 = (CCommonMemory *)(*(CCommonMemory **)puVar3);
  *(long *)lift_load(&PTR_pSceVal_00bc3c78, 0, 8) = lVar7;
  *(long *)lift_load(&PTR_pSceFVal_00bc11e8, 0, 8) = lVar7 + 0x5ec;
  uVar6 = (decltype(uVar6))CCommonMemory_partyData(pCVar5,0);
  puVar3 = (decltype(puVar3))lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  pvVar8 = *(void **)lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  *(undefined8 *)lift_load(&PTR_pPartyData_00bc2b00, 0, 8) = uVar6;
  free(pvVar8);
  pvVar8 = calloc(1,320000);
  *(void **)puVar3 = pvVar8;
  *(long *)(puVar3 + 8) = (long)pvVar8 + 160000;
  xpLibgte_InitMatrixStack();
  Title_ActionBufferInit();
  if (*(char *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5c6) != '\t') {
    local_250 = CONCAT26(*(short *)puVar4 << 1,0x18a00000000);
    XpPs1VRam_clearImage((PS1_RECT *)&local_250,'\0','\0','\0');
  }
  // NOTE: hand-fixed: Ghidra split this 0x200-byte CLUT buffer (sp-0x248..sp-0x48) into ~60 locals, which the host
  // compiler does not lay out contiguously. It is 8 zero bytes followed by 0xff, uploaded with loadClut below.
  alignas(8) unsigned char clut_buf[0x200];
  memset(clut_buf, 0xff, sizeof(clut_buf));
  memset(clut_buf, 0, 8);
  local_250 = (decltype(local_250))lift_load(&DAT_00a02578, 0, 8);
  XpPs1VRam_loadClut((PS1_RECT *)&local_250,(uint *)clut_buf);
  xpLibgpu_DrawSync(0);
  InitControllData();
  puVar3 = (decltype(puVar3))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  uVar1 = *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  LIFT_DATA_PTR_BYTE(0xabfca8) = 0xff;
  *(uint *)puVar3 = uVar1 | 0x2000;
  puVar3 = (decltype(puVar3))lift_load(&PTR_WindowProc_00bc5800, 0, 8);
  LIFT_DATA_PTR_BYTE(0xac1560) = 0;
  puVar4 = (decltype(puVar4))lift_load(&PTR_WindowSysData_00bc3d28, 0, 8);
  *puVar3 = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_CtrlWaitCount_00bc0510, 0, 8);
  *(undefined8 *)(puVar4 + 8) = 0;
  *(undefined8 *)puVar4 = 0;
  *(undefined8 *)(puVar4 + 0x18) = 0;
  *(undefined8 *)(puVar4 + 0x10) = 0;
  *(undefined4 *)(puVar4 + 0x20) = 0;
  *puVar3 = 0;
  CTCFWin_SetTitleFlag(true);
  Title_TitleMainInit((Title *)nullptr);  // NOTE: hand-fixed: x0 was a leftover register; TitleMainInit ignores this
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_TitleInit(0x5ebbfcUL, (void *)static_cast<void (*)(Title *)>(&Title_TitleInit));
