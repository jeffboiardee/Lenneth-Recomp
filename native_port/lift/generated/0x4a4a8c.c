#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaStateAbiAttack @ 0x4a4a8c

/* CMenuCampCharaStateAbiAttack_CMenuCampCharaStateAbiAttack(CMenuCampMain*, CampDataBaseManager*)
    */

void __thiscall
CMenuCampCharaStateAbiAttack_CMenuCampCharaStateAbiAttack(CMenuCampCharaStateAbiAttack *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  ulong uVar1;
  long lVar2;
  undefined *puVar3;
  bool bVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  void *pvVar7;
  int iVar8;
  long lVar9;
  undefined8 *puVar10;
  long lVar11;
  ulong uVar12;
  undefined8 uVar13;
  CSSBPManager *this_00;
  StInfoSSAE *pSVar14;
  void *__src;
  size_t __n;
  ulong uVar15;
  ulong uVar16;
  float fVar17;
  undefined2 local_160;
  undefined1 local_15e;
  byte local_c4;
  byte local_c3;
  byte local_c2;
  byte local_c1;
  
  lVar2 = tpidr_el0;
  lVar9 = *(long *)(lVar2 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc0c38, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined **)self = puVar3 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x35;
                    /* try { // try from 004a4aec to 004a4b13 has its CatchHandler @ 004a4fd4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Abi_Attack");
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004a4b18 to 004a4b1b has its CatchHandler @ 004a4fbc */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar3 = this_00;
  }
                    /* try { // try from 004a4b20 to 004a4b5b has its CatchHandler @ 004a4fd4 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(this_00);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateAbiAttackPosTbl_00bc1a80, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),8,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004a4b68 to 004a4c3b has its CatchHandler @ 004a4fd0 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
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
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
  }
  pSVar14 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xc0) = pSVar14;
                    /* try { // try from 004a4c44 to 004a4d0f has its CatchHandler @ 004a4fd4 */
  fVar17 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar14,fVar17,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xc0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x0;
  iVar8 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  *(int *)(((unsigned char *)self) + 0xbc) = iVar8;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),iVar8 + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2779);
  uVar13 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
  uVar6 = (decltype(uVar6))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xbc));
  CSprSSBP_StInfoSSAE_SetString((int)uVar13,(char *)0x0,uVar6);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa0) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x4,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes4_00bc0c70, 0, 8));
  iVar8 = *(int *)(((unsigned char *)self) + 0xbc);
  if (iVar8 == 1) {
                    /* try { // try from 004a4d24 to 004a4d2f has its CatchHandler @ 004a4fcc */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
    if ((local_c4 >> 2 & 1) != 0) {
      iVar8 = 0x104;
      goto LAB_004a4d50;
    }
    iVar8 = *(int *)(((unsigned char *)self) + 0xbc);
  }
  iVar8 = iVar8 * 10;
LAB_004a4d50:
  uVar16 = 0;
  do {
                    /* try { // try from 004a4d98 to 004a4ddf has its CatchHandler @ 004a4fe0 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xbc));
    if ((uVar16 == local_c3) ||
       (CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xbc)), uVar16 == local_c2
       )) {
      bVar4 = true;
    }
    else {
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xbc));
      bVar4 = uVar16 == local_c1;
    }
    pSVar14 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + uVar16 * 8 + 0x88));
    *(undefined2 *)(((unsigned char *)pSVar14) + 5) = 0x101;
                    /* try { // try from 004a4df8 to 004a4e03 has its CatchHandler @ 004a4fd8 */
    CSprSSBP_StInfoSSAE_SetPrio(pSVar14,0x2788);
    if (!bVar4) {
                    /* try { // try from 004a4e54 to 004a4e87 has its CatchHandler @ 004a4fdc */
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar14,3,false);
      uVar6 = (decltype(uVar6))CampDataBaseManager_getAbilityName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar14,(char *)0x0,uVar6);
    }
    else {
                    /* try { // try from 004a4e08 to 004a4e4b has its CatchHandler @ 004a4fe4 */
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar14,0,false);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar14,1,false);
      uVar6 = (decltype(uVar6))CampDataBaseManager_getAbilityName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar14,(char *)0x0,uVar6);
    }
    bVar4 = bVar4;
    puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xd0));
    if (puVar10 == *(undefined8 **)(((unsigned char *)self) + 0xd8)) {
      __src = *(void **)(((unsigned char *)self) + 200);
      __n = (long)puVar10 - (long)__src;
      uVar1 = ((long)__n >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar1) {
                    /* try { // try from 004a4fac to 004a4fb3 has its CatchHandler @ 004a4fb8 */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar11 = (long)*(undefined8 **)(((unsigned char *)self) + 0xd8) - (long)__src >> 3;
      uVar15 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar11 * -0x5555555555555555) < 0x555555555555555) {
        uVar12 = lVar11 * 0x5555555555555556;
        uVar15 = uVar1;
        if (uVar1 <= uVar12) {
          uVar15 = uVar12;
        }
        if (uVar15 != 0) goto LAB_004a4ef8;
        pvVar7 = (void *)0x0;
      }
      else {
LAB_004a4ef8:
                    /* try { // try from 004a4f00 to 004a4f03 has its CatchHandler @ 004a4fd8 */
        pvVar7 = (decltype(pvVar7))lift_new(uVar15 * 0x18);
      }
      puVar10 = (undefined8 *)((long)pvVar7 + ((long)__n >> 3) * 8);
      *puVar10 = (undefined8)(pSVar14);
      *(bool *)(puVar10 + 1) = bVar4;
      *(int *)((long)puVar10 + 0xc) = (int)uVar16;
      *(int *)(puVar10 + 2) = iVar8;
      *(undefined1 *)((long)puVar10 + 0xb) = local_15e;
      *(undefined2 *)((long)puVar10 + 9) = local_160;
      if (0 < (long)__n) {
        memcpy((void *)((long)puVar10 - __n),__src,__n);
      }
      *(void **)(((unsigned char *)self) + 200) = (void *)((long)puVar10 - __n);
      *(undefined8 **)(((unsigned char *)self) + 0xd0) = puVar10 + 3;
      *(void **)(((unsigned char *)self) + 0xd8) = (void *)((long)pvVar7 + uVar15 * 0x18);
      if (__src != (void *)0x0) {
        lift_delete(__src);
      }
    }
    else {
      *puVar10 = (undefined8)(pSVar14);
      *(bool *)(puVar10 + 1) = bVar4;
      *(int *)((long)puVar10 + 0xc) = (int)uVar16;
      *(int *)(puVar10 + 2) = iVar8;
      *(undefined1 *)((long)puVar10 + 0xb) = local_15e;
      *(undefined2 *)((long)puVar10 + 9) = local_160;
      *(undefined8 **)(((unsigned char *)self) + 0xd0) = puVar10 + 3;
    }
    uVar16 = uVar16 + 1;
    iVar8 = iVar8 + 2;
    if (uVar16 == 3) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar2 + 0x28) != lVar9) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampCharaStateAbiAttack_CMenuCampCharaStateAbiAttack(0x3a4a8cUL, (void *)static_cast<void (*)(CMenuCampCharaStateAbiAttack *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateAbiAttack_CMenuCampCharaStateAbiAttack));
