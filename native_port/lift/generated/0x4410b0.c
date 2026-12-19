#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMemCardAccessBase @ 0x4410b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMemCardAccessBase_CMemCardAccessBase() */

void __thiscall CMemCardAccessBase_CMemCardAccessBase(CMemCardAccessBase *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined4 uVar7;
  CChrSlot *pCVar8;
  ulong uVar9;
  CSSBPManager *this_00;
  CVPDataBase *pCVar10;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc0e20, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009dd348, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009dd340, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x315) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined **)self = puVar4 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar1;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
                    /* try { // try from 00441114 to 0044111b has its CatchHandler @ 0044149c */
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00441120 to 00441123 has its CatchHandler @ 00441488 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar4 = this_00;
  }
                    /* try { // try from 00441128 to 0044112f has its CatchHandler @ 0044149c */
  uVar7 = (decltype(uVar7))CSSBPManager_CreateGroup(this_00);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar7;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x314) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x318) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x316) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x38c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x328) = 0;
  *(undefined8 *)(((unsigned char *)self) + 800) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x330) = 0x0;
                    /* try { // try from 00441160 to 004412af has its CatchHandler @ 004414a4 */
  pCVar8 = (CChrSlot *)(lift_new(0xa8));
  *(undefined4 *)(((unsigned char *)pCVar8) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 8) = 0;
  *(undefined8 *)pCVar8 = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x2f) = 0;
  *(CChrSlot **)(((unsigned char *)self) + 0x150) = pCVar8;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x30) = uVar7;
  CChrSlot_InitSprite(pCVar8,0,0,0,0,0);
  pCVar8 = (CChrSlot *)(*(CChrSlot **)(((unsigned char *)self) + 0x150));
  ((unsigned char *)pCVar8)[0x34] = (unsigned char)0x0;
  CChrSlot_updateDisp(pCVar8);
  pCVar8 = (CChrSlot *)(lift_new(0xa8));
  *(undefined4 *)(((unsigned char *)pCVar8) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x2c) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x28) = 1;
  *(undefined8 *)(((unsigned char *)pCVar8) + 8) = 0;
  *(undefined8 *)pCVar8 = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x33) = 0;
  *(CChrSlot **)(((unsigned char *)self) + 0x158) = pCVar8;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x30) = *(undefined4 *)(((unsigned char *)self) + 0x60);
  CChrSlot_InitSprite(pCVar8,*(int *)(((unsigned char *)self) + 0x170),1,0,0,0);
  pCVar8 = (CChrSlot *)(*(CChrSlot **)(((unsigned char *)self) + 0x158));
  ((unsigned char *)pCVar8)[0x34] = (unsigned char)0x0;
  CChrSlot_updateDisp(pCVar8);
  pCVar8 = (CChrSlot *)(lift_new(0xa8));
  *(undefined4 *)(((unsigned char *)pCVar8) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x2c) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x28) = 2;
  *(undefined8 *)(((unsigned char *)pCVar8) + 8) = 0;
  *(undefined8 *)pCVar8 = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x33) = 0;
  *(CChrSlot **)(((unsigned char *)self) + 0x160) = pCVar8;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x30) = *(undefined4 *)(((unsigned char *)self) + 0x60);
  CChrSlot_InitSprite(pCVar8,*(int *)(((unsigned char *)self) + 0x170),2,0,0,0);
  pCVar8 = (CChrSlot *)(*(CChrSlot **)(((unsigned char *)self) + 0x160));
  ((unsigned char *)pCVar8)[0x34] = (unsigned char)0x0;
  CChrSlot_updateDisp(pCVar8);
  pCVar8 = (CChrSlot *)(lift_new(0xa8));
  *(undefined4 *)(((unsigned char *)pCVar8) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x2c) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x28) = 3;
  *(undefined8 *)(((unsigned char *)pCVar8) + 8) = 0;
  *(undefined8 *)pCVar8 = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)pCVar8) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x33) = 0;
  *(CChrSlot **)(((unsigned char *)self) + 0x168) = pCVar8;
  *(undefined4 *)(((unsigned char *)pCVar8) + 0x30) = *(undefined4 *)(((unsigned char *)self) + 0x60);
  CChrSlot_InitSprite(pCVar8,*(int *)(((unsigned char *)self) + 0x170),3,0,0,0);
  pCVar8 = (CChrSlot *)(*(CChrSlot **)(((unsigned char *)self) + 0x168));
  ((unsigned char *)pCVar8)[0x34] = (unsigned char)0x0;
  CChrSlot_updateDisp(pCVar8);
  *(undefined8 *)(((unsigned char *)self) + 0xec) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x315) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xcc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xac) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x9c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x94) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x8c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x84) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x7c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x33c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x334) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
                    /* try { // try from 004412fc to 0044130f has its CatchHandler @ 0044149c */
  CMemCardAccessBase_updateMCData(self);
  CMemCardAccessBase_updateSlotCards(self,-1);
  puVar6 = (decltype(puVar6))lift_load(&PTR_CMemCardAccessBasePosTbl_00bc2780, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_CMemCardAccessBasePosTblA_00bc0e08, 0, 8);
  memcpy((*(unsigned char **)&PTR_CMemCardAccessBasePosTbl_00bc2780) + 0x378,lift_load(&PTR_CMemCardAccessBasePosTblA_00bc0e08, 0, 8),0x128)
  ;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar10 == (CVPDataBase *)0x0) {
                    /* try { // try from 00441340 to 00441347 has its CatchHandler @ 004414a0 */
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044134c to 0044134f has its CatchHandler @ 0044148c */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
                    /* try { // try from 00441354 to 0044135f has its CatchHandler @ 004414a0 */
  uVar9 = (decltype(uVar9))CVPDataBase_IsCeraficGateSaveData(pCVar10,0);
  if ((uVar9 & 1) != 0) {
    memcpy(puVar6 + 0x378,lift_load(&PTR_CMemCardAccessBasePosTblB_00bc0080, 0, 8),0x128);
  }
  memcpy(puVar6 + 0x4a0,puVar5 + 0x128,0x128);
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
  if (pCVar10 == (CVPDataBase *)0x0) {
                    /* try { // try from 00441390 to 00441397 has its CatchHandler @ 004414a0 */
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044139c to 0044139f has its CatchHandler @ 0044148c */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
                    /* try { // try from 004413a4 to 004413af has its CatchHandler @ 004414a0 */
  uVar9 = (decltype(uVar9))CVPDataBase_IsCeraficGateSaveData(pCVar10,1);
  puVar3 = (decltype(puVar3))lift_load(&PTR_CMemCardAccessBasePosTblB_00bc0080, 0, 8);
  if ((uVar9 & 1) != 0) {
    memcpy(puVar6 + 0x4a0,(*(unsigned char **)&PTR_CMemCardAccessBasePosTblB_00bc0080) + 0x128,0x128);
  }
  memcpy(puVar6 + 0x5c8,puVar5 + 0x250,0x128);
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
  if (pCVar10 == (CVPDataBase *)0x0) {
                    /* try { // try from 004413e4 to 004413eb has its CatchHandler @ 004414a0 */
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004413f0 to 004413f3 has its CatchHandler @ 0044148c */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
                    /* try { // try from 004413f8 to 00441403 has its CatchHandler @ 004414a0 */
  uVar9 = (decltype(uVar9))CVPDataBase_IsCeraficGateSaveData(pCVar10,2);
  if ((uVar9 & 1) != 0) {
    memcpy(puVar6 + 0x5c8,puVar3 + 0x250,0x128);
  }
  memcpy(puVar6 + 0x6f0,puVar5 + 0x378,0x128);
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
  if (pCVar10 == (CVPDataBase *)0x0) {
                    /* try { // try from 00441430 to 00441437 has its CatchHandler @ 004414a0 */
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044143c to 0044143f has its CatchHandler @ 0044148c */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
                    /* try { // try from 00441444 to 0044144f has its CatchHandler @ 004414a0 */
  uVar9 = (decltype(uVar9))CVPDataBase_IsCeraficGateSaveData(pCVar10,3);
  if ((uVar9 & 1) == 0) {
    return;
  }
  memcpy(puVar6 + 0x6f0,puVar3 + 0x378,0x128);
  return;
}


static lift_fn_register lift_reg_CMemCardAccessBase_CMemCardAccessBase(0x3410b0UL, (void *)static_cast<void (*)(CMemCardAccessBase *)>(&CMemCardAccessBase_CMemCardAccessBase));
