#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0043db64(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8);
// CMenuCloud @ 0x43d650

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuCloud_CMenuCloud() */

void __thiscall CMenuCloud_CMenuCloud(CMenuCloud *self)

{
  CMenuCloud *pCVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined4 uVar6;
  CSprSSBP *this_00;
  undefined8 *puVar7;
  void *pvVar8;
  long lVar9;
  long lVar10;
  CSSBPManager *pCVar11;
  StInfoSSAE *this_01;
  float fVar12;
  undefined1 auStack_148 [256];
  long local_48;
  
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009dd348, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009dd340, 0, 8);
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc2048, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar3;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined **)self = puVar5 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 0043d6c0 to 0043d6e3 has its CatchHandler @ 0043db4c */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar11 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar11 == (CSSBPManager *)0x0) {
    pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043d6e8 to 0043d6eb has its CatchHandler @ 0043db28 */
    CSSBPManager_CSSBPManager(pCVar11);
    *(CSSBPManager **)puVar5 = pCVar11;
  }
                    /* try { // try from 0043d6f0 to 0043d70b has its CatchHandler @ 0043db4c */
  uVar6 = (decltype(uVar6))CSSBPManager_CreateGroup(pCVar11);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar6;
  pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
  if (pCVar11 == (CSSBPManager *)0x0) {
    pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043d710 to 0043d713 has its CatchHandler @ 0043db24 */
    CSSBPManager_CSSBPManager(pCVar11);
    *(CSSBPManager **)puVar5 = pCVar11;
  }
                    /* try { // try from 0043d718 to 0043d743 has its CatchHandler @ 0043db4c */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,9);
  pCVar1 = (CMenuCloud *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuCloudPosTbl_00bc53a0, 0, 8),(StInfoSSAE **)pCVar1,6,(void *)0x0,
             (StAutoBindOption *)0x0);
                    /* try { // try from 0043d74c to 0043d7d3 has its CatchHandler @ 0043db50 */
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar1,0x2711);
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
                    /* try { // try from 0043d7d8 to 0043d843 has its CatchHandler @ 0043db4c */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar1,1,false);
  this_01 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar12 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_01,fVar12,40.0);
  puVar5 = (decltype(puVar5))lift_load(&PTR_StrCMenuCloudTop_00bc0a78, 0, 8);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x68) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x0,*(undefined8 *)puVar5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x1,*(undefined8 *)(puVar5 + 8));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x2,*(undefined8 *)(puVar5 + 0x10));
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x0;
  puVar7 = (undefined8 *)(malloc(0xdc));
  *(undefined8 **)(((unsigned char *)self) + 0xb0) = puVar7;
  puVar7[1] = (undefined8)(0);
  *puVar7 = (undefined8)(0);
  puVar7[3] = (undefined8)(0);
  puVar7[2] = (undefined8)(0);
  puVar7[5] = (undefined8)(0);
  puVar7[4] = (undefined8)(0);
  puVar7[7] = (undefined8)(0);
  puVar7[6] = (undefined8)(0);
  puVar7[9] = (undefined8)(0);
  puVar7[8] = (undefined8)(0);
  puVar7[0xb] = (undefined8)(0);
  puVar7[10] = (undefined8)(0);
  puVar7[0xd] = (undefined8)(0);
  puVar7[0xc] = (undefined8)(0);
  puVar7[0xf] = (undefined8)(0);
  puVar7[0xe] = (undefined8)(0);
  puVar7[0x11] = (undefined8)(0);
  puVar7[0x10] = (undefined8)(0);
  puVar7[0x13] = (undefined8)(0);
  puVar7[0x12] = (undefined8)(0);
  puVar7[0x15] = (undefined8)(0);
  puVar7[0x14] = (undefined8)(0);
  puVar7[0x17] = (undefined8)(0);
  puVar7[0x16] = (undefined8)(0);
  puVar7[0x19] = (undefined8)(0);
  puVar7[0x18] = (undefined8)(0);
  *(undefined8 *)((long)puVar7 + 0xd4) = 0;
  *(undefined8 *)((long)puVar7 + 0xcc) = 0;
  pvVar8 = malloc(0x2364);
  *(void **)(((unsigned char *)self) + 200) = pvVar8;
  memset(pvVar8,0,0x2364);
                    /* try { // try from 0043d8ac to 0043d8b7 has its CatchHandler @ 0043db40 */
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x60),1);
                    /* try { // try from 0043d8bc to 0043d8db has its CatchHandler @ 0043db44 */
  lVar9 = (decltype(lVar9))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xb0),auStack_148,0);
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x58),1);
                    /* try { // try from 0043d8e0 to 0043d8eb has its CatchHandler @ 0043db3c */
  lVar10 = (decltype(lVar10))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 200),auStack_148,0);
  if ((lVar9 != 0) && (lVar10 != 0)) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
  }
  puVar7 = (undefined8 *)(malloc(0xdc));
  *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar7;
  puVar7[1] = (undefined8)(0);
  *puVar7 = (undefined8)(0);
  puVar7[3] = (undefined8)(0);
  puVar7[2] = (undefined8)(0);
  puVar7[5] = (undefined8)(0);
  puVar7[4] = (undefined8)(0);
  puVar7[7] = (undefined8)(0);
  puVar7[6] = (undefined8)(0);
  puVar7[9] = (undefined8)(0);
  puVar7[8] = (undefined8)(0);
  puVar7[0xb] = (undefined8)(0);
  puVar7[10] = (undefined8)(0);
  puVar7[0xd] = (undefined8)(0);
  puVar7[0xc] = (undefined8)(0);
  puVar7[0xf] = (undefined8)(0);
  puVar7[0xe] = (undefined8)(0);
  puVar7[0x11] = (undefined8)(0);
  puVar7[0x10] = (undefined8)(0);
  puVar7[0x13] = (undefined8)(0);
  puVar7[0x12] = (undefined8)(0);
  puVar7[0x15] = (undefined8)(0);
  puVar7[0x14] = (undefined8)(0);
  puVar7[0x17] = (undefined8)(0);
  puVar7[0x16] = (undefined8)(0);
  puVar7[0x19] = (undefined8)(0);
  puVar7[0x18] = (undefined8)(0);
  *(undefined8 *)((long)puVar7 + 0xd4) = 0;
  *(undefined8 *)((long)puVar7 + 0xcc) = 0;
  pvVar8 = malloc(0x2364);
  *(void **)(((unsigned char *)self) + 0xd0) = pvVar8;
  memset(pvVar8,0,0x2364);
                    /* try { // try from 0043d948 to 0043d953 has its CatchHandler @ 0043db40 */
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x60),2);
                    /* try { // try from 0043d958 to 0043d977 has its CatchHandler @ 0043db44 */
  lVar9 = (decltype(lVar9))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xb8),auStack_148,0);
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x58),2);
                    /* try { // try from 0043d97c to 0043d987 has its CatchHandler @ 0043db3c */
  lVar10 = (decltype(lVar10))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xd0),auStack_148,0);
  if ((lVar9 != 0) && (lVar10 != 0)) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
  }
  puVar7 = (undefined8 *)(malloc(0xdc));
  *(undefined8 **)(((unsigned char *)self) + 0xc0) = puVar7;
  puVar7[1] = (undefined8)(0);
  *puVar7 = (undefined8)(0);
  puVar7[3] = (undefined8)(0);
  puVar7[2] = (undefined8)(0);
  puVar7[5] = (undefined8)(0);
  puVar7[4] = (undefined8)(0);
  puVar7[7] = (undefined8)(0);
  puVar7[6] = (undefined8)(0);
  puVar7[9] = (undefined8)(0);
  puVar7[8] = (undefined8)(0);
  puVar7[0xb] = (undefined8)(0);
  puVar7[10] = (undefined8)(0);
  puVar7[0xd] = (undefined8)(0);
  puVar7[0xc] = (undefined8)(0);
  puVar7[0xf] = (undefined8)(0);
  puVar7[0xe] = (undefined8)(0);
  puVar7[0x11] = (undefined8)(0);
  puVar7[0x10] = (undefined8)(0);
  puVar7[0x13] = (undefined8)(0);
  puVar7[0x12] = (undefined8)(0);
  puVar7[0x15] = (undefined8)(0);
  puVar7[0x14] = (undefined8)(0);
  puVar7[0x17] = (undefined8)(0);
  puVar7[0x16] = (undefined8)(0);
  puVar7[0x19] = (undefined8)(0);
  puVar7[0x18] = (undefined8)(0);
  *(undefined8 *)((long)puVar7 + 0xd4) = 0;
  *(undefined8 *)((long)puVar7 + 0xcc) = 0;
  pvVar8 = malloc(0x2364);
  *(void **)(((unsigned char *)self) + 0xd8) = pvVar8;
  memset(pvVar8,0,0x2364);
                    /* try { // try from 0043d9e4 to 0043d9ef has its CatchHandler @ 0043db40 */
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x60),3);
                    /* try { // try from 0043d9f4 to 0043da13 has its CatchHandler @ 0043db44 */
  lVar9 = (decltype(lVar9))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xc0),auStack_148,0);
  lift_fcall(0x33db64UL,(void *)auStack_148,0,0,*(const char **)(LIFT_DATA_AT(0xb25e30UL) + 0x58),3);
                    /* try { // try from 0043da18 to 0043da23 has its CatchHandler @ 0043db3c */
  lVar10 = (decltype(lVar10))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xd8),auStack_148,0);
  if ((lVar9 != 0) && (lVar10 != 0)) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
  }
  pvVar8 = calloc(1,0x594);
  *(void **)(((unsigned char *)self) + 0xe0) = pvVar8;
                    /* try { // try from 0043da44 to 0043dadb has its CatchHandler @ 0043db48 */
  fine_lib_Lib_FileManager_loadBinary(pvVar8,"VP_SYSTEMDATA",0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x80) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  if (((unsigned char *)self)[0xe9] == (unsigned char)0x0) {
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),2,false);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0;
  }
  else {
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),1,false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  }
  *(undefined4 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xeb) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCloud_CMenuCloud(0x33d650UL, (void *)static_cast<void (*)(CMenuCloud *)>(&CMenuCloud_CMenuCloud));
