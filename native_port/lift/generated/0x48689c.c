#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaStateAbiMagic @ 0x48689c

/* CMenuCampCharaStateAbiMagic_CMenuCampCharaStateAbiMagic(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateAbiMagic_CMenuCampCharaStateAbiMagic(CMenuCampCharaStateAbiMagic *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  ulong uVar2;
  long lVar3;
  bool bVar4;
  undefined4 uVar5;
  StInfoSSAE *pSVar6;
  undefined8 uVar7;
  void *pvVar8;
  undefined8 *puVar9;
  long lVar10;
  ulong uVar11;
  long lVar12;
  CMenuCampCharaStateAbiMagic *pCVar13;
  undefined8 uVar14;
  uint uVar15;
  uint uVar16;
  CSSBPManager *this_00;
  void *__src;
  size_t __n;
  ulong uVar17;
  int iVar18;
  float fVar19;
  undefined2 local_164;
  undefined1 local_162;
  byte local_c0 [80];
  long local_70;
  
  lVar3 = tpidr_el0;
  local_70 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc0278) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined **)self = puVar1;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x36;
                    /* try { // try from 004868fc to 00486923 has its CatchHandler @ 00486cfc */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Abi_Magic");
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00486928 to 0048692b has its CatchHandler @ 00486cec */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
                    /* try { // try from 00486930 to 00486973 has its CatchHandler @ 00486cfc */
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
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateAbiMagicPosTbl_00bc01d0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),0xf,(void *)0x0,(StAutoBindOption *)0x0);
  lVar12 = 0;
  pCVar13 = (CMenuCampCharaStateAbiMagic *)(((unsigned char *)self) + 0x78);
  pSVar6 = (StInfoSSAE *)(*(StInfoSSAE **)pCVar13);
  while( true ) {
    if (pSVar6 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0048699c to 004869ab has its CatchHandler @ 00486d08 */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar6,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)pCVar13) + lVar12),0x2711);
    }
    lVar12 = lVar12 + 8;
    if (lVar12 == 0x78) break;
    pSVar6 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)pCVar13) + lVar12));
  }
  pSVar6 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xf8) = pSVar6;
                    /* try { // try from 004869b8 to 00486a83 has its CatchHandler @ 00486cfc */
  fVar19 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar6,fVar19,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xf8) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),1,false);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf0) = 0x0;
  iVar18 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  uVar14 = *(undefined8 *)(((unsigned char *)self) + 0xd8);
  *(int *)(((unsigned char *)self) + 0xf4) = iVar18;
  uVar7 = (decltype(uVar7))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar18);
  CSprSSBP_StInfoSSAE_SetString((int)uVar14,(char *)0x0,uVar7);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xd8) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xd8),(char *)0x4,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes3_00bc18c0, 0, 8));
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),*(int *)(((unsigned char *)self) + 0xf4) + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2779);
  lVar12 = 0;
  iVar18 = 0;
  do {
    pSVar6 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar12 * 8 + 0x88));
                    /* try { // try from 00486ad8 to 00486ae3 has its CatchHandler @ 00486d0c */
    CSprSSBP_StInfoSSAE_SetPrio(pSVar6,0x2788);
    *(undefined2 *)(((unsigned char *)pSVar6) + 5) = 0x101;
                    /* try { // try from 00486af4 to 00486afb has its CatchHandler @ 00486d04 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf4));
    uVar15 = (uint)local_c0[lVar12];
    if (uVar15 != 0) {
      uVar16 = (uint)local_c0[lVar12];
      if (0xc < uVar15) {
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar6,3,false);
        uVar7 = (decltype(uVar7))CampDataBaseManager_getMagicName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar15);
        CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x0,uVar7);
      }
      else {
                    /* try { // try from 00486b14 to 00486c07 has its CatchHandler @ 00486d0c */
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar6,0,false);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
        uVar7 = (decltype(uVar7))CampDataBaseManager_getMagicName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar16);
        CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x0,uVar7);
      }
      bVar4 = 0xc >= uVar15;
      puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x108));
      if (puVar9 == *(undefined8 **)(((unsigned char *)self) + 0x110)) {
        __src = *(void **)(((unsigned char *)self) + 0x100);
        __n = (long)puVar9 - (long)__src;
        uVar2 = ((long)__n >> 3) * -0x5555555555555555 + 1;
        if (0xaaaaaaaaaaaaaaa < uVar2) {
                    /* try { // try from 00486cdc to 00486ce3 has its CatchHandler @ 00486ce8 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar10 = (long)*(undefined8 **)(((unsigned char *)self) + 0x110) - (long)__src >> 3;
        uVar17 = 0xaaaaaaaaaaaaaaa;
        if ((ulong)(lVar10 * -0x5555555555555555) < 0x555555555555555) {
          uVar11 = lVar10 * 0x5555555555555556;
          uVar17 = uVar2;
          if (uVar2 <= uVar11) {
            uVar17 = uVar11;
          }
          if (uVar17 != 0) goto LAB_00486bfc;
          pvVar8 = (void *)0x0;
        }
        else {
LAB_00486bfc:
          pvVar8 = (decltype(pvVar8))lift_new(uVar17 * 0x18);
        }
        puVar9 = (undefined8 *)((long)pvVar8 + ((long)__n >> 3) * 8);
        *puVar9 = (undefined8)(pSVar6);
        *(bool *)(puVar9 + 1) = bVar4;
        *(uint *)((long)puVar9 + 0xc) = uVar16;
        *(int *)(puVar9 + 2) = (int)lVar12;
        *(undefined1 *)((long)puVar9 + 0xb) = local_162;
        *(undefined2 *)((long)puVar9 + 9) = local_164;
        if (0 < (long)__n) {
          memcpy((void *)((long)puVar9 - __n),__src,__n);
        }
        *(void **)(((unsigned char *)self) + 0x100) = (void *)((long)puVar9 - __n);
        *(undefined8 **)(((unsigned char *)self) + 0x108) = puVar9 + 3;
        *(void **)(((unsigned char *)self) + 0x110) = (void *)((long)pvVar8 + uVar17 * 0x18);
        if (__src != (void *)0x0) {
          lift_delete(__src);
        }
      }
      else {
        *puVar9 = (undefined8)(pSVar6);
        *(bool *)(puVar9 + 1) = bVar4;
        *(uint *)((long)puVar9 + 0xc) = uVar16;
        *(int *)(puVar9 + 2) = (int)lVar12;
        *(undefined1 *)((long)puVar9 + 0xb) = local_162;
        *(undefined2 *)((long)puVar9 + 9) = local_164;
        *(undefined8 **)(((unsigned char *)self) + 0x108) = puVar9 + 3;
      }
      iVar18 = iVar18 + 1;
    }
    lVar12 = lVar12 + 1;
    if (lVar12 == 10) {
      if (iVar18 < 10) {
        pCVar13 = (CMenuCampCharaStateAbiMagic *)(((unsigned char *)self) + (long)iVar18 * 8 + 0x88);
        iVar18 = iVar18 + -10;
        do {
                    /* try { // try from 00486c8c to 00486c93 has its CatchHandler @ 00486d00 */
          CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar13,false);
          bVar4 = iVar18 != -1;
          iVar18 = iVar18 + 1;
          pCVar13 = (CMenuCampCharaStateAbiMagic *)(((unsigned char *)pCVar13) + 8);
        } while (bVar4);
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar3 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampCharaStateAbiMagic_CMenuCampCharaStateAbiMagic(0x38689cUL, (void *)static_cast<void (*)(CMenuCampCharaStateAbiMagic *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateAbiMagic_CMenuCampCharaStateAbiMagic));
