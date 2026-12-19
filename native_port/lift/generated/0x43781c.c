#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuOptionEnv @ 0x43781c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionEnv_CMenuOptionEnv() */

void __thiscall CMenuOptionEnv_CMenuOptionEnv(CMenuOptionEnv *self)

{
  long lVar1;
  undefined *puVar2;
  undefined4 uVar3;
  ScrollModule *this_00;
  CSprSSBP *this_01;
  StSaveData *this_02;
  ulong uVar4;
  StInfoSSAE *this_03;
  CSSBPManager *pCVar5;
  CVPDataBase *this_04;
  long lVar6;
  float fVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 local_80;
  long local_78;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc0b08, 0, 8);
  uVar10 = (decltype(uVar10))lift_load(&DAT_009ddf70, 0, 8);
  uVar8 = (decltype(uVar8))lift_load(&_DAT_009dd340, 0, 8);
  lVar1 = tpidr_el0;
  local_78 = *(long *)(lVar1 + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = lift_load(&_UNK_009dd348, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar8;
  uVar9 = (decltype(uVar9))lift_load(&_UNK_009ddf68, 0, 8);
  uVar8 = (decltype(uVar8))lift_load(&_DAT_009ddf60, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined **)self = puVar2 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x28c) = uVar10;
  *(undefined8 *)(((unsigned char *)self) + 0x280) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0x278) = uVar8;
  *(undefined4 *)(((unsigned char *)self) + 0x288) = 1;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 004378b0 to 004378cb has its CatchHandler @ 00437cd4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  *(undefined8 *)(((unsigned char *)self) + 0x2d8) = 0;
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 004378d0 to 00437903 has its CatchHandler @ 00437cbc */
  ScrollModule_ScrollModule(this_00,631.0,346.0,0x271a,1198.0,468.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x270) = this_00;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x198) = (StInfoSSAE *)0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x210) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x208) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x220) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x218) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x230) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x228) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x240) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x238) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x250) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x248) = 0;
  *(undefined8 *)(((unsigned char *)self) + 600) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar5 == (CSSBPManager *)0x0) {
                    /* try { // try from 0043793c to 00437943 has its CatchHandler @ 00437cd4 */
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00437948 to 0043794b has its CatchHandler @ 00437cac */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar2 = pCVar5;
  }
                    /* try { // try from 00437950 to 00437957 has its CatchHandler @ 00437cd4 */
  uVar3 = (decltype(uVar3))CSSBPManager_CreateGroup(pCVar5);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar3;
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  local_80 = (decltype(local_80))lift_load(&DAT_009dd438, 0, 8);
  if (pCVar5 == (CSSBPManager *)0x0) {
                    /* try { // try from 00437970 to 00437977 has its CatchHandler @ 00437cd0 */
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043797c to 0043797f has its CatchHandler @ 00437ca8 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar2 = pCVar5;
  }
                    /* try { // try from 00437984 to 004379ab has its CatchHandler @ 00437cd0 */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,0);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuOptionEnvPosTbl_00bc4570, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0x198),
             0x19,*(void **)(((unsigned char *)self) + 0x270),(StAutoBindOption *)&local_80);
  lVar6 = 0;
  do {
    this_03 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar6 * 8 + 0x198));
    if (this_03 == (StInfoSSAE *)0x0) goto switchD_00437a24_caseD_f;
    CSprSSBP_StInfoSSAE_SetGroup(this_03,*(int *)(((unsigned char *)self) + 0x60));
    switch((int)lVar6) {
    case 1:
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      break;
    case 2:
    case 3:
    case 4:
    case 5:
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,true);
      *(undefined2 *)(((unsigned char *)this_03) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetKeyLock(this_03,true,false);
      goto LAB_00437b00;
    case 6:
    case 7:
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      CSprSSBP_StInfoSSAE_ChangeAnime(this_03,1,false);
      CSprSSBP_StInfoSSAE_SetFrame(this_03,10);
      goto LAB_004379e4;
    case 8:
    case 9:
    case 10:
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      CSprSSBP_StInfoSSAE_BindTouch(this_03,-0x15e,-0x20,0x15e,0x20);
      goto LAB_004379e4;
    case 0xb:
    case 0xe:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
      FLabel_addPosition(*(FLabel **)(((unsigned char *)this_03) + 0x9c8),10.0,1.0);
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      break;
    case 0xc:
    case 0xd:
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x270),this_03);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,true);
      *(undefined2 *)(((unsigned char *)this_03) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetKeyLock(this_03,true,false);
LAB_00437b00:
      ((unsigned char *)this_03)[0x30fc] = (unsigned char)0x1;
      break;
    case 0x17:
                    /* try { // try from 004379d4 to 00437b3f has its CatchHandler @ 00437cdc */
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,false);
      goto LAB_004379e4;
    case 0x18:
      fVar7 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
      CSprSSBP_StInfoSSAE_SetPos(this_03,fVar7,40.0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,false);
LAB_004379e4:
      *(undefined2 *)(((unsigned char *)this_03) + 5) = 0x101;
    }
switchD_00437a24_caseD_f:
    puVar2 = (decltype(puVar2))lift_load(&PTR_ConfigEnvTbl_00bc41d8, 0, 8);
    lVar6 = lVar6 + 1;
    if (lVar6 == 0x19) {
                    /* try { // try from 00437b54 to 00437bff has its CatchHandler @ 00437cd8 */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x230),(char *)0x0,"%s",
                 *(undefined8 *)lift_load(&PTR_ConfigEnvTbl_00bc41d8, 0, 8));
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x238),(char *)0x0,"%s",*(undefined8 *)(puVar2 + 8));
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x1f0),(char *)0x1,"%s",*(undefined8 *)(puVar2 + 0x10))
      ;
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x1f0),(char *)0x2,"%s",*(undefined8 *)(puVar2 + 0x18))
      ;
      uVar8 = (decltype(uVar8))lift_load(&DAT_009dde30, 0, 8);
      *(undefined8 *)(((unsigned char *)self) + 0x2a0) = *(undefined8 *)(((unsigned char *)self) + 0x200);
      *(undefined8 *)(((unsigned char *)self) + 0x298) = *(undefined8 *)(((unsigned char *)self) + 0x1f8);
      *(undefined8 *)(((unsigned char *)self) + 0x2a8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x2d8) = uVar8;
      *(undefined8 *)(((unsigned char *)self) + 0x2b8) = *(undefined8 *)(((unsigned char *)self) + 0x1b0);
      *(undefined8 *)(((unsigned char *)self) + 0x2b0) = *(undefined8 *)(((unsigned char *)self) + 0x1a8);
      *(undefined8 *)(((unsigned char *)self) + 0x2d0) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      *(undefined8 *)(((unsigned char *)self) + 0x260) = 0;
      *(undefined4 *)(((unsigned char *)self) + 0x268) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x2c8) = *(undefined8 *)(((unsigned char *)self) + 0x1c0);
      *(undefined8 *)(((unsigned char *)self) + 0x2c0) = *(undefined8 *)(((unsigned char *)self) + 0x1b8);
      puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
      if (*(long *)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8) == 0) {
        this_02 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 00437c04 to 00437c07 has its CatchHandler @ 00437ca4 */
        CVPSystemData_StSaveData_StSaveData(this_02);
        *(StSaveData **)puVar2 = this_02;
      }
                    /* try { // try from 00437c0c to 00437c2f has its CatchHandler @ 00437cd8 */
      uVar4 = (decltype(uVar4))CVPSystemData_Load();
      puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      if ((uVar4 & 1) == 0) {
                    /* try { // try from 00437c50 to 00437c63 has its CatchHandler @ 00437cd8 */
        CMenuOptionEnv_setDefault(self);
      }
      else {
        this_04 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
        if (this_04 == (CVPDataBase *)0x0) {
          this_04 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00437c34 to 00437c37 has its CatchHandler @ 00437ca0 */
          CVPDataBase_CVPDataBase(this_04);
          *(CVPDataBase **)puVar2 = this_04;
        }
        uVar8 = *(undefined8 *)(((unsigned char *)this_04) + 0x10);
        uVar10 = *(undefined8 *)(((unsigned char *)this_04) + 0xc);
        uVar9 = *(undefined8 *)(((unsigned char *)this_04) + 4);
        *(undefined8 *)(((unsigned char *)self) + 0x28c) = *(undefined8 *)(((unsigned char *)this_04) + 0x18);
        *(undefined8 *)(((unsigned char *)self) + 0x284) = uVar8;
        *(undefined8 *)(((unsigned char *)self) + 0x280) = uVar10;
        *(undefined8 *)(((unsigned char *)self) + 0x278) = uVar9;
      }
      CMenuOptionEnv_updateAnime(self,true);
      *(undefined4 *)(((unsigned char *)self) + 0x2e0) = 0;
      if (*(long *)(lVar1 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuOptionEnv_CMenuOptionEnv(0x33781cUL, (void *)static_cast<void (*)(CMenuOptionEnv *)>(&CMenuOptionEnv_CMenuOptionEnv));
