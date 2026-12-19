#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuDLCTop @ 0x43cea8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuDLCTop_CMenuDLCTop() */

void __thiscall CMenuDLCTop_CMenuDLCTop(CMenuDLCTop *self)

{
  CMenuDLCTop *pCVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  CSprSSBP *this_00;
  CMenuDLCProp *this_01;
  CSSBPManager *pCVar6;
  StInfoSSAE *this_02;
  float fVar7;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  uVar3 = (decltype(uVar3))lift_load(&_UNK_009dd348, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_DAT_009dd340, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa4) = 0xffffffff00000000;
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc2950, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar2;
  *(undefined **)self = puVar4 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 8) = 9;
                    /* try { // try from 0043cf04 to 0043cf27 has its CatchHandler @ 0043d124 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Contents");
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043cf2c to 0043cf2f has its CatchHandler @ 0043d108 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 0043cf34 to 0043cf4f has its CatchHandler @ 0043d124 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(pCVar6);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)puVar4);
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043cf54 to 0043cf57 has its CatchHandler @ 0043d104 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 0043cf5c to 0043cf87 has its CatchHandler @ 0043d124 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar6,9);
  pCVar1 = (CMenuDLCTop *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuDLCTopPosTbl_00bc3ac8, 0, 8),(StInfoSSAE **)pCVar1,5,(void *)0x0
             ,(StAutoBindOption *)0x0);
                    /* try { // try from 0043cf90 to 0043cfff has its CatchHandler @ 0043d120 */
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
                    /* try { // try from 0043d004 to 0043d0bb has its CatchHandler @ 0043d124 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar1,1,false);
  this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar7 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_02,fVar7,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x68) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x78) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x80) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2788);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x80),(char *)0x0,*(undefined8 *)lift_load(&PTR_BookMes_00bc5fc0, 0, 8));
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0x101;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x54) = 0;
  this_01 = (CMenuDLCProp *)(lift_new(0x210));
                    /* try { // try from 0043d0c0 to 0043d0c3 has its CatchHandler @ 0043d10c */
  CMenuDLCProp_CMenuDLCProp(this_01);
  *(CMenuDLCProp **)(((unsigned char *)self) + 0x98) = this_01;
  *(undefined4 *)(((unsigned char *)this_01) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_01) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_01) + 0x50) = 0x3f666666;
  }
  ((unsigned char *)this_01)[0x4c] = (unsigned char)0x1;
  *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuDLCTop_CMenuDLCTop(0x33cea8UL, (void *)static_cast<void (*)(CMenuDLCTop *)>(&CMenuDLCTop_CMenuDLCTop));
