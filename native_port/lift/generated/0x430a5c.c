#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00431bb0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_00431bb0");
// CMenuLibrary @ 0x430a5c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuLibrary_CMenuLibrary() */

void __thiscall CMenuLibrary_CMenuLibrary(CMenuLibrary *self)

{
  bool bVar1;
  long lVar2;
  CMenuLibrary *pCVar3;
  void *pvVar4;
  long lVar5;
  undefined8 uVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined4 uVar10;
  int iVar11;
  CSprSSBP *this_00;
  ulong uVar12;
  uint uVar13;
  StInfoSSAE *this_01;
  CVPDataBase *pCVar14;
  StSaveData *pSVar15;
  undefined8 uVar16;
  CSSBPManager *pCVar17;
  long lVar18;
  uint uVar19;
  uint uVar20;
  float fVar21;
    alignas(8) unsigned char frame_a0[0x18];
  char acStack_88 [16];
  long local_78;
  
  uVar6 = (decltype(uVar6))lift_load(&_UNK_009dd348, 0, 8);
  uVar16 = (decltype(uVar16))lift_load(&_DAT_009dd340, 0, 8);
  lVar5 = tpidr_el0;
  local_78 = *(long *)(lVar5 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  puVar7 = (decltype(puVar7))lift_load(&PTR_vtable_00bc3270, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar16;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined **)self = puVar7 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x124) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x128) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 7;
                    /* try { // try from 00430ae4 to 00430b07 has its CatchHandler @ 004311d4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Library");
  puVar7 = (decltype(puVar7))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar17 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar17 == (CSSBPManager *)0x0) {
    pCVar17 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00430b0c to 00430b0f has its CatchHandler @ 00431180 */
    CSSBPManager_CSSBPManager(pCVar17);
    *(CSSBPManager **)puVar7 = pCVar17;
  }
                    /* try { // try from 00430b14 to 00430b2f has its CatchHandler @ 004311d4 */
  uVar10 = (decltype(uVar10))CSSBPManager_CreateGroup(pCVar17);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar10;
  pCVar17 = (CSSBPManager *)(*(CSSBPManager **)puVar7);
  if (pCVar17 == (CSSBPManager *)0x0) {
    pCVar17 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00430b34 to 00430b37 has its CatchHandler @ 0043117c */
    CSSBPManager_CSSBPManager(pCVar17);
    *(CSSBPManager **)puVar7 = pCVar17;
  }
                    /* try { // try from 00430b3c to 00430b67 has its CatchHandler @ 004311d4 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar17,9);
  pCVar3 = (CMenuLibrary *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuLibraryPosTbl_00bc2a78, 0, 8),(StInfoSSAE **)pCVar3,7,
             (void *)0x0,(StAutoBindOption *)0x0);
                    /* try { // try from 00430b70 to 00430c0f has its CatchHandler @ 004311e8 */
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar3,0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
                    /* try { // try from 00430c20 to 00430c77 has its CatchHandler @ 004311d4 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar3,1,false);
  this_01 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar21 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_01,fVar21,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x68) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x78) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2788);
  puVar7 = (decltype(puVar7))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar14 == (CVPDataBase *)0x0) {
                    /* try { // try from 00430c88 to 00430c8f has its CatchHandler @ 004311a8 */
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00430c94 to 00430c97 has its CatchHandler @ 00431178 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar7 = pCVar14;
  }
                    /* try { // try from 00430c9c to 00430ce7 has its CatchHandler @ 004311a8 */
  uVar12 = (decltype(uVar12))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar14,0x80);
  puVar9 = (decltype(puVar9))lift_load(&PTR_singleton_00bc59b8, 0, 8);
  puVar8 = (decltype(puVar8))lift_load(&PTR_singleton_00bc3b70, 0, 8);
  if ((uVar12 & 1) != 0) {
    if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3b70, 0, 8) & 1) == 0) &&
       (iVar11 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), iVar11 != 0)) {
      memset(puVar9 + 8,0,0x420);
      lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar9,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
    }
    fine_lib_Lib_GameCenterManager_SetAchievementID((Lib_GameCenterManager *)lift_load(&PTR_singleton_00bc59b8, 0, 8),"CgkI6M2Vg8gcEAIQTw");
  }
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar7);
  if (pCVar14 == (CVPDataBase *)0x0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00430cec to 00430cef has its CatchHandler @ 00431174 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar7 = pCVar14;
  }
                    /* try { // try from 00430cf4 to 00430d1f has its CatchHandler @ 004311a8 */
  uVar12 = (decltype(uVar12))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar14,0x40);
  if ((uVar12 & 1) != 0) {
    if (((*puVar8 & 1) == 0) && (iVar11 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), iVar11 != 0))
    {
      memset(puVar9 + 8,0,0x420);
      lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar9,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
    }
    fine_lib_Lib_GameCenterManager_SetAchievementID((Lib_GameCenterManager *)lift_load(&PTR_singleton_00bc59b8, 0, 8),"CgkI6M2Vg8gcEAIQUA");
  }
  puVar8 = (decltype(puVar8))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  uVar20 = 0;
  uVar19 = 0;
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar7);
  while( true ) {
    if (pCVar14 == (CVPDataBase *)0x0) {
                    /* try { // try from 00430d6c to 00430d73 has its CatchHandler @ 004311ec */
      pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00430d78 to 00430d7b has its CatchHandler @ 004311d8 */
      CVPDataBase_CVPDataBase(pCVar14);
      *(CVPDataBase **)puVar7 = pCVar14;
    }
                    /* try { // try from 00430d80 to 00430d9f has its CatchHandler @ 004311ec */
    uVar12 = (decltype(uVar12))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar14,0x80);
    pSVar15 = (StSaveData *)(*(StSaveData **)puVar8);
    if ((uVar12 & 1) == 0) {
      if (pSVar15 == (StSaveData *)0x0) {
                    /* try { // try from 00430dc4 to 00430dcb has its CatchHandler @ 004311ec */
        pSVar15 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 00430dd0 to 00430dd3 has its CatchHandler @ 004311b4 */
        CVPSystemData_StSaveData_StSaveData(pSVar15);
        *(StSaveData **)puVar8 = pSVar15;
      }
      uVar13 = (uint)((1 << (ulong)(uVar20 & 0x1f) & (int)*(short *)(((unsigned char *)pSVar15) + 0xfc)) != 0);
    }
    else {
      if (pSVar15 == (StSaveData *)0x0) {
        pSVar15 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 00430da4 to 00430da7 has its CatchHandler @ 004311b8 */
        CVPSystemData_StSaveData_StSaveData(pSVar15);
        *(StSaveData **)puVar8 = pSVar15;
      }
      uVar13 = 1;
      *(ushort *)(((unsigned char *)pSVar15) + 0xfc) =
           *(ushort *)(((unsigned char *)pSVar15) + 0xfc) | (ushort)(1 << (ulong)(uVar20 & 0x1f));
    }
    uVar20 = uVar20 + 1;
    uVar19 = uVar19 + uVar13;
    if (uVar20 == 0xc) break;
    pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar7);
  }
                    /* try { // try from 00430de0 to 00430deb has its CatchHandler @ 004311b0 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x80) + 5) = 0x101;
  uVar16 = *(undefined8 *)(((unsigned char *)self) + 0x80);
                    /* try { // try from 00430e18 to 00430e2f has its CatchHandler @ 004311a4 */
  lift_fcall(0x331bb0UL,(void *)acStack_88,0,0,(int)((float)uVar19 / 12.0f * 100.0f));
  lift_string_lift_string(((lift_string *)frame_a0),acStack_88);
  pvVar4 = (void *)((ulong)((lift_string *)frame_a0) | 1);
  if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
    pvVar4 = (*((void **)((char *)frame_a0 + 0x10)));
  }
                    /* try { // try from 00430e44 to 00430e4f has its CatchHandler @ 00431188 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar16,(char *)0x0,pvVar4);
  if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_a0 + 0x10))));
  }
                    /* try { // try from 00430e68 to 00430e97 has its CatchHandler @ 004311b0 */
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x80) + 0x8d8),14.0,-1.0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2788);
  bVar1 = 0xb < uVar19;
  if (*(long *)puVar7 == 0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00430e9c to 00430e9f has its CatchHandler @ 00431170 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar7 = pCVar14;
  }
                    /* try { // try from 00430ea4 to 00430ebf has its CatchHandler @ 004311b0 */
  uVar12 = (decltype(uVar12))CVPDataBase_IsVoiceCollectionRate100();
  if ((uVar12 & 1) == 0) {
    bVar1 = false;
  }
  else {
    pSVar15 = (StSaveData *)(*(StSaveData **)puVar8);
    if (pSVar15 == (StSaveData *)0x0) {
      pSVar15 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 00430ec4 to 00430ec7 has its CatchHandler @ 0043116c */
      CVPSystemData_StSaveData_StSaveData(pSVar15);
      *(StSaveData **)puVar8 = pSVar15;
    }
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xf0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xe8) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xe0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xd8) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xd0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 200) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xc0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xb8) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xb0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xa8) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0xa0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x98) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x90) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x88) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x80) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x78) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x70) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x68) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x60) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x58) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x50) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x48) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x40) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)pSVar15) + 0x38) = 0xffffffffffffffff;
  }
  int lift_voice_have = 0, lift_voice_total = 0;
  if (*(short *)lift_load(&PTR_usVoiceSerialNumber_00bc1170, 0, 8) != 0) {
    lVar18 = 0;
    do {
      lVar2 = lVar18 * 2;
      lVar18 = lVar18 + 1;
    } while (*(short *)((*(unsigned char **)&PTR_usVoiceSerialNumber_00bc1170) + lVar2 + 2) != 0);
    pSVar15 = (StSaveData *)(*(StSaveData **)puVar8);
    iVar11 = 0;
    do {
      if (pSVar15 == (StSaveData *)0x0) {
                    /* try { // try from 00430f6c to 00430f73 has its CatchHandler @ 004311bc */
        pSVar15 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 00430f78 to 00430f7b has its CatchHandler @ 004311c0 */
        CVPSystemData_StSaveData_StSaveData(pSVar15);
        *(StSaveData **)puVar8 = pSVar15;
      }
      lift_voice_have += (((unsigned char *)pSVar15)[0x38 + (iVar11 >> 3)] >> (iVar11 & 7)) & 1;
      iVar11 = iVar11 + 1;
    } while ((int)lVar18 != iVar11);
    lift_voice_total = (int)lVar18;
  }
                    /* try { // try from 00430f9c to 00430fa7 has its CatchHandler @ 004311ac */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  uVar16 = *(undefined8 *)(((unsigned char *)self) + 0x88);
                    /* try { // try from 00430fe4 to 00430ffb has its CatchHandler @ 004311a0 */
  {
    // disasm 0x330fa8-0x330fe0: percent = have/total*100, with (0, 1%] shown as 1
    float r = (float)lift_voice_have / (float)lift_voice_total;
    int pct = (r > 0.0f && !(r > 0.01f)) ? 1 : (int)(r * 100.0f);
    lift_fcall(0x331bb0UL,(void *)acStack_88,0,0,pct);
  }
  lift_string_lift_string(((lift_string *)frame_a0),acStack_88);
  pvVar4 = (void *)((ulong)((lift_string *)frame_a0) | 1);
  if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
    pvVar4 = (*((void **)((char *)frame_a0 + 0x10)));
  }
                    /* try { // try from 00431010 to 0043101b has its CatchHandler @ 00431184 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar16,(char *)0x0,pvVar4);
  if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_a0 + 0x10))));
  }
                    /* try { // try from 00431034 to 00431087 has its CatchHandler @ 004311ac */
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x8d8),14.0,-1.0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  if (bVar1) {
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),2,false);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0;
  }
  else {
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),1,false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined2 *)(((unsigned char *)self) + 0x120) = 0x101;
  if (*(long *)(lVar5 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuLibrary_CMenuLibrary(0x330a5cUL, (void *)static_cast<void (*)(CMenuLibrary *)>(&CMenuLibrary_CMenuLibrary));
