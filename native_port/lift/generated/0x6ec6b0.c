// NOTE: hand-fixed: RealSENo is read through its GOT slot (Ghidra used the slot's low byte); StopSE (0x4c75a8) and
// AfxAppDeleteReq (0x3ffcc0) is called by vaddr (undeclared).
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FieldLoad @ 0x6ec6b0

/* Title_FieldLoad(int) */

void Title_FieldLoad(int param_1)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  ushort uVar8;
  undefined4 uVar9;
  undefined8 *puVar10;
  Title *self;
  void **ppvVar11;
  int iVar12;
  long lVar13;
  void *pvVar14;
  byte bVar15;
  long lVar16;
  
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x18] != '\0') {
    return;
  }
  xpLibgpu_DrawSync(0);
  puVar6 = (decltype(puVar6))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  FClearOTag((ulong *)lift_load(&PTR_OdTable_00bc2c68, 0, 8),0x4d);
  FClearOTag((ulong *)(puVar6 + 0xa00),0x4d);
  xpLibgpu_SetDispMask(0);
  xpLibgpu_ClearOffscreenDrawBuffer(1);
  xpLibgpu_SetDispMask(0);
  puVar3 = (decltype(puVar3))lift_load(&PTR_pSound_00bc5c48, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_RealSENo_00bbfca8, 0, 8);
  if (*(byte *)puVar2 != 0xff) {
    lift_fcall(0x4c75a8UL, *(CSoundDriver **)lift_load(&PTR_pSound_00bc5c48, 0, 8), (uint)*(byte *)puVar2);  // CSoundDriver::StopSE(unsigned int)
    *puVar2 = 0xff;
    xpLibgpu_VSync(3);
  }
  Title_InitEnvCampMode();
  puVar2 = (decltype(puVar2))lift_load(&PTR_FldDB_00bc4348, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  (*(unsigned char **)&PTR_FldDB_00bc4348)[0x33] = 0;
  lVar16 = *(long *)puVar5;
  *(undefined2 *)(puVar2 + 0x31) = 0;
  puVar2[0xb3] = 0;
  *(undefined2 *)(puVar2 + 0xb1) = 0;
  *(undefined8 *)(lVar16 + 0x88) = 0;
  *(undefined8 *)(lVar16 + 0x98) = 0;
  *(undefined8 *)(lVar16 + 0xa8) = 0;
  *(undefined8 *)(lVar16 + 0xb8) = 0;
  *(undefined8 *)(lVar16 + 200) = 0;
  *(undefined8 *)(lVar16 + 0xd8) = 0;
  *(undefined8 *)(lVar16 + 0xe8) = 0;
  *(undefined8 *)(lVar16 + 0xf8) = 0;
  *(undefined8 *)(lVar16 + 0x108) = 0;
  *(undefined8 *)(lVar16 + 0x118) = 0;
  *(undefined8 *)(lVar16 + 0x128) = 0;
  *(undefined8 *)(lVar16 + 0x138) = 0;
  *(undefined8 *)(lVar16 + 0x148) = 0;
  *(undefined4 *)(lVar16 + 0x160) = 0;
  *(undefined4 *)(lVar16 + 0x3f8) = 0xffff;
  *(undefined2 *)(lVar16 + 0x5ba) = 0xffff;
  *(undefined1 *)(lVar16 + 0x1224) = 0;
  *(undefined8 *)(lVar16 + 0x68) = 0;
  *(undefined1 *)(lVar16 + 0x1226) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_pSceFVal_00bc11e8, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&DAT_00a1aba8, 0, 8);
  if ((param_1 & 0xfffffffdU) == 0) {
    puVar10 = (undefined8 *)CCommonMemory_getScenarioBuffer(*(CCommonMemory **)lift_load(&PTR_pCM_00bc1c60, 0, 8));
    puVar4 = (decltype(puVar4))lift_load(&PTR_pSceVal_00bc3c78, 0, 8);
    *(undefined8 **)lift_load(&PTR_pSceVal_00bc3c78, 0, 8) = puVar10;
    *(long *)puVar2 = (long)puVar10 + 0x5ec;
    *(undefined8 *)((long)puVar10 + 0x1e4) = 0;
    *(undefined8 *)((long)puVar10 + 0x1dc) = 0;
    puVar10[0x39] = (undefined8)(0);
    puVar10[0x38] = (undefined8)(0);
    puVar10[0x3b] = (undefined8)(0);
    puVar10[0x3a] = (undefined8)(0);
    puVar10[0x35] = (undefined8)(0);
    puVar10[0x34] = (undefined8)(0);
    puVar10[0x37] = (undefined8)(0);
    puVar10[0x36] = (undefined8)(0);
    puVar10[0x31] = (undefined8)(0);
    puVar10[0x30] = (undefined8)(0);
    puVar10[0x33] = (undefined8)(0);
    puVar10[0x32] = (undefined8)(0);
    puVar10[0x2d] = (undefined8)(0);
    puVar10[0x2c] = (undefined8)(0);
    puVar10[0x2f] = (undefined8)(0);
    puVar10[0x2e] = (undefined8)(0);
    puVar10[0x29] = (undefined8)(0);
    puVar10[0x28] = (undefined8)(0);
    puVar10[0x2b] = (undefined8)(0);
    puVar10[0x2a] = (undefined8)(0);
    puVar10[0x25] = (undefined8)(0);
    puVar10[0x24] = (undefined8)(0);
    puVar10[0x27] = (undefined8)(0);
    puVar10[0x26] = (undefined8)(0);
    puVar10[0x21] = (undefined8)(0);
    puVar10[0x20] = (undefined8)(0);
    puVar10[0x23] = (undefined8)(0);
    puVar10[0x22] = (undefined8)(0);
    puVar10[0x1d] = (undefined8)(0);
    puVar10[0x1c] = (undefined8)(0);
    puVar10[0x1f] = (undefined8)(0);
    puVar10[0x1e] = (undefined8)(0);
    puVar10[0x19] = (undefined8)(0);
    puVar10[0x18] = (undefined8)(0);
    puVar10[0x1b] = (undefined8)(0);
    puVar10[0x1a] = (undefined8)(0);
    puVar10[0x15] = (undefined8)(0);
    puVar10[0x14] = (undefined8)(0);
    puVar10[0x17] = (undefined8)(0);
    puVar10[0x16] = (undefined8)(0);
    puVar10[0x11] = (undefined8)(0);
    puVar10[0x10] = (undefined8)(0);
    puVar10[0x13] = (undefined8)(0);
    puVar10[0x12] = (undefined8)(0);
    puVar10[0xd] = (undefined8)(0);
    puVar10[0xc] = (undefined8)(0);
    puVar10[0xf] = (undefined8)(0);
    puVar10[0xe] = (undefined8)(0);
    puVar10[9] = (undefined8)(0);
    puVar10[8] = (undefined8)(0);
    puVar10[0xb] = (undefined8)(0);
    puVar10[10] = (undefined8)(0);
    puVar10[5] = (undefined8)(0);
    puVar10[4] = (undefined8)(0);
    puVar10[7] = (undefined8)(0);
    puVar10[6] = (undefined8)(0);
    puVar10[1] = (undefined8)(0);
    *puVar10 = (undefined8)(0);
    puVar10[3] = (undefined8)(0);
    puVar10[2] = (undefined8)(0);
    puVar10 = (undefined8 *)(*(undefined8 **)puVar2);
    puVar10[0x20] = (undefined8)(0);
    puVar10[0x1d] = (undefined8)(0);
    puVar10[0x1c] = (undefined8)(0);
    puVar10[0x1f] = (undefined8)(0);
    puVar10[0x1e] = (undefined8)(0);
    puVar10[0x19] = (undefined8)(0);
    puVar10[0x18] = (undefined8)(0);
    puVar10[0x1b] = (undefined8)(0);
    puVar10[0x1a] = (undefined8)(0);
    puVar10[0x15] = (undefined8)(0);
    puVar10[0x14] = (undefined8)(0);
    puVar10[0x17] = (undefined8)(0);
    puVar10[0x16] = (undefined8)(0);
    puVar10[0x11] = (undefined8)(0);
    puVar10[0x10] = (undefined8)(0);
    puVar10[0x13] = (undefined8)(0);
    puVar10[0x12] = (undefined8)(0);
    puVar10[0xd] = (undefined8)(0);
    puVar10[0xc] = (undefined8)(0);
    puVar10[0xf] = (undefined8)(0);
    puVar10[0xe] = (undefined8)(0);
    puVar10[9] = (undefined8)(0);
    puVar10[8] = (undefined8)(0);
    puVar10[0xb] = (undefined8)(0);
    puVar10[10] = (undefined8)(0);
    puVar10[5] = (undefined8)(0);
    puVar10[4] = (undefined8)(0);
    puVar10[7] = (undefined8)(0);
    puVar10[6] = (undefined8)(0);
    puVar10[1] = (undefined8)(0);
    *puVar10 = (undefined8)(0);
    puVar10[3] = (undefined8)(0);
    puVar10[2] = (undefined8)(0);
    lVar16 = *(long *)puVar2;
    *(undefined4 *)(lVar16 + 0x101) = 0xfc000001;
    *(undefined2 *)(lVar16 + 0x105) = 0x780f;
    lVar13 = *(long *)puVar4;
    *(undefined4 *)(lVar13 + 0x20) = 0;
    *(undefined1 *)(lVar13 + 0x6b) = 100;
    lVar16 = *(long *)puVar5;
    *(undefined2 *)(lVar16 + 0x5b6) = 100;
    *(bool *)(lVar13 + 0x6a) = param_1 == 2;
    uVar1 = (decltype(uVar1))lift_load(&DAT_00a1aba8, 0, 8);
  }
  DAT_00a1aba8 = uVar1;
  if (param_1 == 2) {
    *(undefined2 *)(lVar16 + 0x5c6) = 0x107;
    *(undefined8 *)(lVar16 + 0x158) = uVar1;
  }
  else if (param_1 == 1) {
    *(undefined1 *)(lVar16 + 0x5c6) = 1;
    if (((byte)(*(unsigned char **)&PTR_AllFlag1_00bc2158)[2] >> 5 & 1) != 0) {
      lVar13 = *(long *)puVar2;
      if (lVar13 == 0) {
        bVar15 = (decltype(bVar15))lift_load(&DAT_0000002c, 0, 8);
      }
      else {
        bVar15 = *(byte *)(lVar13 + 0x2c);
        if ((*(byte *)(lVar13 + 0x2c) >> 1 & 1) != 0) goto LAB_006ecb1c;
      }
      *(byte *)(lVar13 + 0x2c) = bVar15 | 2;
      (&DAT_00c13a73)[*(byte *)(lVar16 + 0x5eb)] = 0x1e;
      Title_SetupPartyData(1);
      (&DAT_00c13ab5)[*(byte *)(*(long *)puVar5 + 0x5eb)] = 0x1e;
      Title_SetupPartyData(0x17);
      (&DAT_00c13ab8)[*(byte *)(*(long *)puVar5 + 0x5eb)] = 0x1e;
      Title_SetupPartyData(0x18);
    }
  }
  else if (param_1 == 0) {
    *(undefined8 *)(lVar16 + 0x158) = uVar1;
    uVar1 = (decltype(uVar1))lift_load(&DAT_00a1abb0, 0, 8);
    *(undefined2 *)(lVar16 + 0x5c6) = 0x100;
    *(undefined1 *)(lVar16 + 0x1229) = 0;
    *(undefined2 *)(lVar16 + 0x122b) = 0;
    *(undefined8 *)(lVar16 + 0x168) = uVar1;
    *(undefined1 *)(lVar16 + 0x5ea) = 2;
    *(undefined1 *)(lVar16 + 0x122a) = 1;
    memset((void *)(lVar16 + 0xd1e),0,0x498);
    *(undefined4 *)(lVar16 + 0x121e) = 0;
    *(undefined8 *)(lVar16 + 0x1236) = 0;
    *(undefined8 *)(lVar16 + 0x122e) = 0;
    *(undefined8 *)(lVar16 + 0x1246) = 0;
    *(undefined8 *)(lVar16 + 0x123e) = 0;
    *(undefined8 *)(lVar16 + 0x1256) = 0;
    *(undefined8 *)(lVar16 + 0x124e) = 0;
    *(undefined8 *)(lVar16 + 0x1266) = 0;
    *(undefined8 *)(lVar16 + 0x125e) = 0;
    *(undefined8 *)(lVar16 + 0x1276) = 0;
    *(undefined8 *)(lVar16 + 0x126e) = 0;
    *(undefined8 *)(lVar16 + 0x1286) = 0;
    *(undefined8 *)(lVar16 + 0x127e) = 0;
    *(undefined8 *)(lVar16 + 0x1296) = 0;
    *(undefined8 *)(lVar16 + 0x128e) = 0;
    *(undefined8 *)(lVar16 + 0x12a6) = 0;
    *(undefined8 *)(lVar16 + 0x129e) = 0;
    *(undefined8 *)(lVar16 + 0x12b6) = 0;
    *(undefined8 *)(lVar16 + 0x12ae) = 0;
    *(undefined8 *)(lVar16 + 0x12c6) = 0;
    *(undefined8 *)(lVar16 + 0x12be) = 0;
    *(undefined8 *)(lVar16 + 0x12d6) = 0;
    *(undefined8 *)(lVar16 + 0x12ce) = 0;
    *(undefined8 *)(lVar16 + 0x12e6) = 0;
    *(undefined8 *)(lVar16 + 0x12de) = 0;
    *(undefined2 *)(lVar16 + 0x1330) = 0;
    *(undefined4 *)(lVar16 + 0x5c8) = 1;
    Title_SetupPartyData(0);
    Title_SetupPartyData(1);
    Title_SetupPartyData(2);
    Title_SetupPartyData(3);
    Title_SetupPartyData(4);
    Title_SetupPartyData(5);
    Title_SetupPartyData(6);
    Title_SetupPartyData(7);
    Title_SetupPartyData(8);
    Title_SetupPartyData(9);
    Title_SetupPartyData(10);
    Title_SetupPartyData(0xb);
    Title_SetupPartyData(0xc);
    Title_SetupPartyData(0xd);
    Title_SetupPartyData(0xe);
    Title_SetupPartyData(0xf);
    Title_SetupPartyData(0x10);
    Title_SetupPartyData(0x11);
    Title_SetupPartyData(0x12);
    Title_SetupPartyData(0x13);
    Title_SetupPartyData(0x14);
    Title_SetupPartyData(0x15);
    Title_SetupPartyData(0x16);
    Title_SetupPartyData(0x17);
    Title_SetupPartyData(0x18);
    *(undefined1 *)(*(long *)lift_load(&PTR_pPartyData_00bc2b00, 0, 8) + 0xd9) = 2;
    lVar16 = *(long *)puVar5;
    memset((void *)(lVar16 + 0x5f2),0,0x4c8);
    memset((void *)(lVar16 + 0xaba),0,0x264);
    *(undefined8 *)(lVar16 + 0x51e) = 0;
    *(undefined8 *)(lVar16 + 0x516) = 0;
    *(undefined8 *)(lVar16 + 0x52e) = 0;
    *(undefined8 *)(lVar16 + 0x526) = 0;
  }
LAB_006ecb1c:
  CSoundDriver_SetVolumeBalance((uchar)*(undefined8 *)puVar3,*(uchar *)(*(long *)puVar5 + 0x5ed));
  self = (Title *)xpLibgpu_ResetGraph(1);
  Title_TitleAllFree(self);
  puVar7 = (decltype(puVar7))lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_obi_00bc06b8, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_pPrimEnd_00bbfd48, 0, 8);
  ppvVar11 = *(void ***)puVar5;
  if ((*(short *)(ppvVar11 + 0xa0) == 0) || (ppvVar11[0xb] != (void *)0x0)) {
    pvVar14 = *ppvVar11;
  }
  else {
    uVar8 = (decltype(uVar8))Title_GetHeroineFileNo((int)*(short *)((long)ppvVar11 + 0x504));
    lVar16 = *(long *)puVar5;
    *(ushort *)(lVar16 + 0x500) = uVar8;
    uVar9 = (decltype(uVar9))CCD_OpenReadMalloc((void **)(lVar16 + 0x58),(uint)uVar8);
    xpLibgpu_SetDispMask(0);
    xpLibgpu_ResetGraph(1);
    FClearOTag((ulong *)puVar6,0x4d);
    FClearOTag((ulong *)(puVar6 + 0xa00),0x4d);
    ppvVar11 = *(void ***)puVar5;
    lVar16 = *(long *)(puVar7 + (long)*(int *)puVar4 * 8);
    *(long *)puVar3 = lVar16;
    *(long *)puVar2 = lVar16 + 160000;
    *(undefined4 *)(ppvVar11 + 0xc) = uVar9;
    pvVar14 = *ppvVar11;
  }
  if (pvVar14 == (void *)0x0) {
    CCD_OpenReadMalloc(ppvVar11,(uint)*(ushort *)((long)ppvVar11 + 0x4fe));
    xpLibgpu_SetDispMask(0);
    xpLibgpu_ResetGraph(1);
    FClearOTag((ulong *)puVar6,0x4d);
    FClearOTag((ulong *)(puVar6 + 0xa00),0x4d);
    lVar16 = *(long *)(puVar7 + (long)*(int *)puVar4 * 8);
    *(long *)puVar3 = lVar16;
    *(long *)puVar2 = lVar16 + 160000;
  }
  lift_fcall(0x3ffcc0UL);  // AfxAppDeleteReq()
  iVar12 = 0x12bc;
  if (*(short *)(*(long *)puVar5 + 0x504) != 0x800) {
    iVar12 = 0x8f4;
  }
  CBios_checkAndChangeModuleFile(*(CBios **)lift_load(&PTR_pBiosU_00bc5480, 0, 8),iVar12);
  return;
}


static lift_fn_register lift_reg_Title_FieldLoad(0x5ec6b0UL, (void *)static_cast<void (*)(int)>(&Title_FieldLoad));
