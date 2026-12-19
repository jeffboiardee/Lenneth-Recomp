#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateSlotCards @ 0x441c5c

/* CMemCardAccessBase_updateSlotCards(int) */

void __thiscall CMemCardAccessBase_updateSlotCards(CMemCardAccessBase *self,int param_1)

{
  CMemCardAccessBase *pCVar1;
  undefined *puVar2;
  long lVar3;
  CChrSlot *pCVar4;
  int iVar5;
  CVPDataBase *pCVar6;
  CMemCardAccessBase *pCVar7;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441c98 to 00441c9b has its CatchHandler @ 00441f04 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar2 = pCVar6;
  }
  lVar3 = (decltype(lVar3))CVPDataBase_GetSaveDataHead(pCVar6,0);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x70) = 0x1;
  if ((lVar3 == 0) ||
     (((*(short *)(lVar3 + 0xc) == 0 && (*(int *)(lVar3 + 4) == 0)) &&
      (*(char *)(lVar3 + 0xe) == '\0')))) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x70) = 0x0;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else if (param_1 == -1) {
    param_1 = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 0;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else {
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441d10 to 00441d13 has its CatchHandler @ 00441f04 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar2 = pCVar6;
  }
  lVar3 = (decltype(lVar3))CVPDataBase_GetSaveDataHead(pCVar6,1);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x71) = 0x1;
  if ((lVar3 == 0) ||
     (((*(short *)(lVar3 + 0xc) == 0 && (*(int *)(lVar3 + 4) == 0)) &&
      (*(char *)(lVar3 + 0xe) == '\0')))) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x71) = 0x0;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else if (param_1 == -1) {
    param_1 = 1;
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 1;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else {
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441d88 to 00441d8b has its CatchHandler @ 00441f04 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar2 = pCVar6;
  }
  lVar3 = (decltype(lVar3))CVPDataBase_GetSaveDataHead(pCVar6,2);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x72) = 0x1;
  if ((lVar3 == 0) ||
     (((*(short *)(lVar3 + 0xc) == 0 && (*(int *)(lVar3 + 4) == 0)) &&
      (*(char *)(lVar3 + 0xe) == '\0')))) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x72) = 0x0;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else if (param_1 == -1) {
    param_1 = 2;
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 2;
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  else {
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  }
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441e00 to 00441e03 has its CatchHandler @ 00441f04 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar2 = pCVar6;
  }
  lVar3 = (decltype(lVar3))CVPDataBase_GetSaveDataHead(pCVar6,3);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x73) = 0x1;
  if ((lVar3 == 0) ||
     (((*(short *)(lVar3 + 0xc) == 0 && (*(int *)(lVar3 + 4) == 0)) &&
      (*(char *)(lVar3 + 0xe) == '\0')))) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x73) = 0x0;
  }
  else if (param_1 == -1) {
    param_1 = 3;
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 3;
  }
  pCVar7 = (CMemCardAccessBase *)(((unsigned char *)self) + 0x150);
  lVar3 = -0x10;
  if (param_1 != -1) goto LAB_00441ea4;
  do {
    pCVar4 = (CChrSlot *)(*(CChrSlot **)pCVar7);
    ((unsigned char *)pCVar4)[0x34] = (unsigned char)0x1;
    CChrSlot_updateDisp(pCVar4);
    while( true ) {
      lVar3 = lVar3 + 4;
      pCVar7 = (CMemCardAccessBase *)(((unsigned char *)pCVar7) + 8);
      if (lVar3 == 0) {
        if (*(int *)(((unsigned char *)self) + 0x6c) == 2) {
          *(undefined4 *)(((unsigned char *)self) + 0x70) = 0x1010100;
        }
        return;
      }
      if (param_1 == -1) break;
LAB_00441ea4:
      pCVar1 = (CMemCardAccessBase *)(((unsigned char *)self) + lVar3 + (long)param_1 * 0x68 + 0x1cc);
      iVar5 = *(int *)(((unsigned char *)pCVar1) + -0x30);
      if (iVar5 == 0) {
        pCVar4 = (CChrSlot *)(*(CChrSlot **)pCVar7);
        ((unsigned char *)pCVar4)[0x34] = (unsigned char)0x1;
        CChrSlot_updateDisp(pCVar4);
        iVar5 = *(int *)(((unsigned char *)pCVar1) + -0x30);
      }
      CChrSlot_UpdateSprite(*(CChrSlot **)pCVar7,param_1,iVar5,*(int *)(((unsigned char *)pCVar1) + 0x10),*(int *)(((unsigned char *)pCVar1) + -0x20)
                 ,*(int *)(((unsigned char *)pCVar1) + -0x10),*(int *)pCVar1);
    }
  } while( true );
}


static lift_fn_register lift_reg_CMemCardAccessBase_updateSlotCards(0x341c5cUL, (void *)static_cast<void (*)(CMemCardAccessBase *, int)>(&CMemCardAccessBase_updateSlotCards));
