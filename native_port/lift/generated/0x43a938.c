#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuOptionLicense @ 0x43a938

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionLicense_CMenuOptionLicense() */

void __thiscall CMenuOptionLicense_CMenuOptionLicense(CMenuOptionLicense *self)

{
  undefined *puVar1;
  CMenuOptionLicense *pCVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  void *pvVar5;
  ScrollModule *this_00;
  CSprSSBP *this_01;
  CSSBPManager *pCVar6;
  float fVar7;
  
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009dd340, 0, 8);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc12c8) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = lift_load(&_UNK_009dd348, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar3;
  *(undefined **)self = puVar1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  uVar3 = (decltype(uVar3))lift_load(&DAT_009de180, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0xec) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 200) = 0x75700;
  pvVar5 = calloc(1,0x75b00);
  *(void **)(((unsigned char *)self) + 0xa8) = pvVar5;
  pvVar5 = calloc(1,0x75b00);
  *(void **)(((unsigned char *)self) + 0xb0) = pvVar5;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 0043a9f0 to 0043aa17 has its CatchHandler @ 0043abb4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043aa1c to 0043aa1f has its CatchHandler @ 0043ab8c */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043aa24 to 0043aa37 has its CatchHandler @ 0043abb4 */
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(pCVar6);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 0043aa3c to 0043aa6f has its CatchHandler @ 0043ab90 */
  ScrollModule_ScrollModule(this_00,640.0,404.0,0x271a,1180.0,530.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x80) = this_00;
                    /* try { // try from 0043aa74 to 0043aa93 has its CatchHandler @ 0043abb4 */
  ScrollModule_addScrollBar(this_00,0x2724,0.0);
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043aa98 to 0043aa9b has its CatchHandler @ 0043ab88 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043aaa0 to 0043aacb has its CatchHandler @ 0043abb4 */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar6,0);
  pCVar2 = (CMenuOptionLicense *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuOptionLicensePosTbl_00bc5cb8, 0, 8),(StInfoSSAE **)pCVar2,3,
             (void *)0x0,(StAutoBindOption *)0x0);
                    /* try { // try from 0043aad4 to 0043ab13 has its CatchHandler @ 0043abb0 */
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar2,0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
                    /* try { // try from 0043ab14 to 0043ab63 has its CatchHandler @ 0043abac */
  fVar7 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)pCVar2,fVar7,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar2,1,false);
  *(undefined2 *)((unsigned char *)*(StInfoSSAE **)pCVar2 + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar2,0x2788);
  CMenuOptionLicense_loadLicenseTexts(self);
  CMenuOptionLicense_initDrawTexts(self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_alive_00bc3360, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *puVar1 = 1;
  return;
}


static lift_fn_register lift_reg_CMenuOptionLicense_CMenuOptionLicense(0x33a938UL, (void *)static_cast<void (*)(CMenuOptionLicense *)>(&CMenuOptionLicense_CMenuOptionLicense));
