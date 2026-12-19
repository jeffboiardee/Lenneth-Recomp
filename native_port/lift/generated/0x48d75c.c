#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampRest @ 0x48d75c

/* CMenuCampRest_CMenuCampRest(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampRest_CMenuCampRest(CMenuCampRest *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  char *pcVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  CommonDialog *pCVar5;
  char *pcVar6;
  int iVar7;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc3288, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x80) = 0xffffffff;
  *(undefined **)self = puVar2 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x21;
                    /* try { // try from 0048d794 to 0048d7a3 has its CatchHandler @ 0048d914 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Rest");
                    /* try { // try from 0048d7a8 to 0048d7ab has its CatchHandler @ 0048d910 */
  iVar3 = CampDataBaseManager_getNowPriod(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
                    /* try { // try from 0048d7b4 to 0048d7b7 has its CatchHandler @ 0048d91c */
  iVar4 = CampDataBaseManager_getPriodMax(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  iVar4 = iVar4 - iVar3;
  if (iVar4 < 1) {
                    /* try { // try from 0048d864 to 0048d86b has its CatchHandler @ 0048d91c */
    pCVar5 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0048d87c to 0048d8af has its CatchHandler @ 0048d8f0 */
    CommonDialog_CommonDialog(pCVar5,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    pcVar6 = (char *)(*(char **)lift_load(&PTR_RestNotText_00bc16c8, 0, 8));
    *(CommonDialog **)(((unsigned char *)self) + 0x78) = pCVar5;
                    /* try { // try from 0048d8c0 to 0048d8d7 has its CatchHandler @ 0048d91c */
    CommonDialog_createLittleLine1OkButton(pCVar5,pcVar6,1);
    CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x78),10);
  }
  else {
    iVar3 = 4;
    if (iVar4 == 1) {
      iVar3 = -1;
    }
    iVar7 = 5;
    if (iVar4 < 3) {
      iVar7 = -1;
    }
                    /* try { // try from 0048d7dc to 0048d7e3 has its CatchHandler @ 0048d918 */
    pCVar5 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0048d7f4 to 0048d827 has its CatchHandler @ 0048d900 */
    CommonDialog_CommonDialog(pCVar5,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    pcVar6 = (char *)(*(char **)lift_load(&PTR_RestMainText_00bc2c88, 0, 8));
    pcVar1 = (char *)(*(char **)((*(unsigned char **)&PTR_RestMainText_00bc2c88) + 8));
    *(CommonDialog **)(((unsigned char *)self) + 0x78) = pCVar5;
                    /* try { // try from 0048d838 to 0048d85f has its CatchHandler @ 0048d918 */
    CommonDialog_createRestMain(pCVar5,pcVar6,pcVar1,1,3,iVar3,iVar7,6);
    CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x78),10);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampRest_CMenuCampRest(0x38d75cUL, (void *)static_cast<void (*)(CMenuCampRest *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampRest_CMenuCampRest));
