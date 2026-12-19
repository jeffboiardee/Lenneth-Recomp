#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampItem @ 0x483d7c

/* CMenuCampItem_CMenuCampItem(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItem_CMenuCampItem(CMenuCampItem *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  byte bVar2;
  int iVar3;
  CSSBPManager *this_00;
  StInfoSSAE *pSVar4;
  float fVar5;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ac8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x25;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 00483db0 to 00483e07 has its CatchHandler @ 004840c0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item");
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemPosTbl_00bc06d8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),7,(void *)0x0,(StAutoBindOption *)0x0);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00483e0c to 00483e0f has its CatchHandler @ 004840ac */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
                    /* try { // try from 00483e14 to 00483e1f has its CatchHandler @ 004840c0 */
  iVar3 = CSSBPManager_CreateGroup(this_00);
  *(int *)(((unsigned char *)self) + 0x60) = iVar3;
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00483e2c to 00483ee3 has its CatchHandler @ 004840bc */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),iVar3);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
  }
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xb0) = pSVar4;
                    /* try { // try from 00483eec to 004840a7 has its CatchHandler @ 004840c0 */
  fVar5 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar4,fVar5,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xb0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xc0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xc0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xd0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 200) = *(StInfoSSAE **)(((unsigned char *)self) + 0x98);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 200) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  bVar2 = CampDataBaseManager_isEnterCreateItemMode();
  ((unsigned char *)self)[0xb8] = (unsigned char)(bVar2 & 1);
  iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  if ((((iVar3 < 0x170) ||
       (iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68)),
       0x1a4 < iVar3)) &&
      ((iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68)), iVar3 < 1000
       || (iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68)),
          0x3ee < iVar3)))) &&
     ((iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68)), iVar3 < 0x3ef
      || (iVar3 = CampDataBaseManager_getmMapNo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68)),
         0x457 < iVar3)))) {
    pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0));
    *(StInfoSSAE **)(((unsigned char *)self) + 0xd8) = pSVar4;
    if (((unsigned char *)self)[0xb8] == (unsigned char)0x0) {
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar4,2,false);
      goto LAB_00484078;
    }
  }
  else {
    pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0));
    *(StInfoSSAE **)(((unsigned char *)self) + 0xd8) = pSVar4;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x1;
  }
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar4,1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd8) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),1,false);
LAB_00484078:
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampItem_CMenuCampItem(0x383d7cUL, (void *)static_cast<void (*)(CMenuCampItem *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItem_CMenuCampItem));
