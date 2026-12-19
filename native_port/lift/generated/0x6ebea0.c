#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// newExec @ 0x6ebea0
extern "C" void FResetGraph(void);

/* Title_CValkyrieTitleApp_newExec() */

undefined8 Title_CValkyrieTitleApp_newExec(void)

{
  unsigned char CVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined4 uVar8;
  Title *self;
  ulong uVar9;
  long lVar10;
  code *pcVar11;
  CMenuManager *pCVar12;
  CVPDataBase *pCVar13;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_obi_00bc06b8, 0, 8);
  iVar2 = *(int *)lift_load(&PTR_obi_00bc06b8, 0, 8);
  *(short *)lift_load(&PTR_AllCount_00bc50f8, 0, 8) = *(short *)lift_load(&PTR_AllCount_00bc50f8, 0, 8) + 1;
  FClearOTag((ulong *)(puVar5 + (long)iVar2 * 0xa00),0x4d);
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  lVar10 = *(long *)((*(unsigned char **)&PTR_pPrimHead_00bc2d78) + (long)*(int *)puVar3 * 8);
  *(long *)lift_load(&PTR_pPrim_00bc00f0, 0, 8) = lVar10;
  pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
  *(long *)lift_load(&PTR_pPrimEnd_00bbfd48, 0, 8) = lVar10 + 160000;
  if (pCVar12 != (CMenuManager *)0x0) {
    if (((unsigned char *)pCVar12)[0x34] != (unsigned char)0x0) goto LAB_006ebf3c;
LAB_006ec02c:
    CursolMain();
    goto LAB_006ec16c;
  }
  pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec01c to 006ec01f has its CatchHandler @ 006ec2d4 */
  CMenuManager_CMenuManager(pCVar12);
  *(CMenuManager **)puVar6 = pCVar12;
  if (((unsigned char *)pCVar12)[0x34] == (unsigned char)0x0) goto LAB_006ec02c;
LAB_006ebf3c:
  if (*(char *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5c6) != '\t') {
    CMenuManager_SetTitleMovieMode(pCVar12,false);
    pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
    if (pCVar12 == (CMenuManager *)0x0) {
      pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ebf74 to 006ebf77 has its CatchHandler @ 006ec2c8 */
      CMenuManager_CMenuManager(pCVar12);
      *(CMenuManager **)puVar6 = pCVar12;
    }
  }
  uVar8 = (decltype(uVar8))CMenuManager_GetNextMainMenu(pCVar12);
  puVar7 = (decltype(puVar7))lift_load(&PTR_CommandData_00bc4b68, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  switch(uVar8) {
  case 2:
    pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
    if (pCVar12 == (CMenuManager *)0x0) {
      pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ebfc4 to 006ebfc7 has its CatchHandler @ 006ec2c0 */
      CMenuManager_CMenuManager(pCVar12);
      *(CMenuManager **)puVar6 = pCVar12;
    }
    pcVar11 = (code *)(*(void **)(puVar7 + 0xc0));
    *(short *)lift_load(&PTR_CommandCode_00bc04d0, 0, 8) = *(short *)(((unsigned char *)pCVar12) + 0x30) + 4;
    if (pcVar11 == (void *)0x0) {
      pcVar11 = (code *)(*(void **)(puVar7 + 0x30));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar11), 0);
    pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
    if (pCVar12 == (CMenuManager *)0x0) {
      pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec008 to 006ec00b has its CatchHandler @ 006ec2bc */
      CMenuManager_CMenuManager(pCVar12);
LAB_006ec13c:
      *(CMenuManager **)puVar6 = pCVar12;
    }
    break;
  case 3:
    pCVar13 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar13 == (CVPDataBase *)0x0) {
      pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 006ec050 to 006ec053 has its CatchHandler @ 006ec2b8 */
      CVPDataBase_CVPDataBase(pCVar13);
      *(CVPDataBase **)puVar4 = pCVar13;
    }
    uVar9 = (decltype(uVar9))CVPDataBase_getIsGoSeraficFlag(pCVar13);
    if ((uVar9 & 1) == 0) {
      pcVar11 = (code *)(*(void **)(puVar7 + 0x60));
    }
    else {
      pCVar13 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
      if (pCVar13 == (CVPDataBase *)0x0) {
        pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 006ec078 to 006ec07b has its CatchHandler @ 006ec2ac */
        CVPDataBase_CVPDataBase(pCVar13);
        *(CVPDataBase **)puVar4 = pCVar13;
      }
      CVPDataBase_setIsGoSeraficFlag(pCVar13,false);
      pCVar13 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
      if (pCVar13 == (CVPDataBase *)0x0) {
        pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 006ec0a0 to 006ec0a3 has its CatchHandler @ 006ec2a8 */
        CVPDataBase_CVPDataBase(pCVar13);
        *(CVPDataBase **)puVar4 = pCVar13;
      }
      CVPDataBase_setIsSeraficMode(pCVar13,true);
      pcVar11 = (code *)(*(void **)(puVar7 + 0x840));
    }
    if (pcVar11 == (void *)0x0) {
      pcVar11 = (code *)(*(void **)(puVar7 + 0x30));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar11), 0);
    pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
    if (pCVar12 == (CMenuManager *)0x0) {
      pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec138 to 006ec13b has its CatchHandler @ 006ec2b0 */
      CMenuManager_CMenuManager(pCVar12);
      goto LAB_006ec13c;
    }
    break;
  default:
    goto switchD_006ebfac_caseD_4;
  case 6:
    pcVar11 = (code *)(*(void **)((*(unsigned char **)&PTR_CommandData_00bc4b68) + 0x7e0));
    if (pcVar11 == (void *)0x0) {
      pcVar11 = (code *)(*(void **)((*(unsigned char **)&PTR_CommandData_00bc4b68) + 0x30));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar11), 0);
    pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
    if (pCVar12 == (CMenuManager *)0x0) {
      pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec0e8 to 006ec0eb has its CatchHandler @ 006ec2b4 */
      CMenuManager_CMenuManager(pCVar12);
      goto LAB_006ec13c;
    }
    break;
  case 8:
    pcVar11 = (code *)(*(void **)((*(unsigned char **)&PTR_CommandData_00bc4b68) + 0x930));
    if (pcVar11 == (void *)0x0) {
      pcVar11 = (code *)(*(void **)((*(unsigned char **)&PTR_CommandData_00bc4b68) + 0x30));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar11), 0);
    goto switchD_006ebfac_caseD_4;
  }
  CMenuManager_CloseTitle(pCVar12);
  pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
joined_r0x006ec108:
  if (pCVar12 == (CMenuManager *)0x0) {
    pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec15c to 006ec15f has its CatchHandler @ 006ec2d0 */
    CMenuManager_CMenuManager(pCVar12);
    *(CMenuManager **)puVar6 = pCVar12;
  }
  CMenuManager_ClearNextMainMenu(pCVar12);
LAB_006ec16c:
  Title_Action();
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x18] != '\0') {
    return 1;
  }
  /* NOTE: hand-fixed: static Title::TitleWindowOut() (ELF 0x5e8594, x0 unset at the call). */
  Title_TitleWindowOut((Title *)nullptr);
  if (*(long *)puVar6 == 0) {
    pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec1fc to 006ec1ff has its CatchHandler @ 006ec2cc */
    CMenuManager_CMenuManager(pCVar12);
    *(CMenuManager **)puVar6 = pCVar12;
    CVar1 = ((unsigned char *)pCVar12)[0x34];
  }
  else {
    CVar1 = *(unsigned char *)(*(long *)puVar6 + 0x34);
  }
  if (CVar1 == (unsigned char)0x0) {
    Title_DemoCheck();
  }
  puVar4 = (decltype(puVar4))lift_load(&PTR_WindowProc_00bc5800, 0, 8);
  /* NOTE: hand-fixed: WindowProc is the byte behind the GOT slot. */
  if (*puVar4 != '\0') {
    xpLibgpu_VSync(0);
    if (*puVar4 == '\x02') {
      xpLibgpu_EnableFlg(0x20);
    }
    xpLibgpu_PutDispDrawEnvDrawOTag((VPSP_DISP_DRAW_ENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + (long)*(int *)puVar3 * 0x80),
               (ulong *)(puVar5 + (long)*(int *)puVar3 * 0xa00));
    *(uint *)puVar3 = *(uint *)puVar3 ^ 1;
    pspSaveUpdate();
    goto LAB_006ec28c;
  }
  xpLibgpu_DrawSync(0);
  pspSaveUpdate();
  xpLibgpu_VSync(0);
  FResetGraph();
  if (*(long *)puVar6 == 0) {
    pCVar12 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ec254 to 006ec257 has its CatchHandler @ 006ec2c4 */
    CMenuManager_CMenuManager(pCVar12);
    *(CMenuManager **)puVar6 = pCVar12;
    if (((unsigned char *)pCVar12)[0x34] != (unsigned char)0x0) goto LAB_006ec23c;
LAB_006ec264:
    xpLibgpu_PutDispDrawEnvDrawOTag((VPSP_DISP_DRAW_ENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + (long)*(int *)puVar3 * 0x80),
               (ulong *)(puVar5 + (long)*(int *)puVar3 * 0xa00));
  }
  else {
    if (*(char *)(*(long *)puVar6 + 0x34) == '\0') goto LAB_006ec264;
LAB_006ec23c:
    uVar9 = (decltype(uVar9))CMenuManager_IsMenuOptionLicense();
    if ((uVar9 & 1) != 0) goto LAB_006ec264;
  }
  *(uint *)puVar3 = *(uint *)puVar3 ^ 1;
LAB_006ec28c:
  GetControllData();
  return 1;
switchD_006ebfac_caseD_4:
  pCVar12 = (CMenuManager *)(*(CMenuManager **)puVar6);
  goto joined_r0x006ec108;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_newExec(0x5ebea0UL, (void *)static_cast<undefined8 (*)()>(&Title_CValkyrieTitleApp_newExec));
