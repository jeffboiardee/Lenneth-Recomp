#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_005ca0dc @ 0x5ca0dc

void FUN_005ca0dc(undefined4 *param_1) LIFT_C_LABEL("FUN_005ca0dc");
void FUN_005ca0dc(undefined4 *param_1)

{
  undefined *puVar1;
  int iVar2;
  ushort *puVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined4 uVar8;
  CVPDataBase *pCVar9;
  float fVar10;
  float fVar11;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  puVar3 = (ushort *)(*(ushort **)(param_1 + 8));
  uVar4 = *puVar3;
  uVar5 = puVar3[1];
  uVar6 = puVar3[2];
  uVar7 = puVar3[3];
  iVar2 = *(int *)(puVar3 + 0x14);
  if (0xfff < uVar4) {
    uVar4 = 0x1000;
  }
  if (0xfff < uVar5) {
    uVar5 = 0x1000;
  }
  if (0xfff < uVar6) {
    uVar6 = 0x1000;
  }
  if (0xfff < uVar7) {
    uVar7 = 0x1000;
  }
  if (iVar2 == 2) {
    uVar8 = *param_1;
    pCVar9 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar9 == (CVPDataBase *)0x0) {
      pCVar9 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 005ca204 to 005ca207 has its CatchHandler @ 005ca2b0 */
      CVPDataBase_CVPDataBase(pCVar9);
      *(CVPDataBase **)puVar1 = pCVar9;
    }
    iVar2 = *(int *)(((unsigned char *)pCVar9) + 4);
  }
  else {
    if (iVar2 != 1) {
      if (iVar2 != 0) {
        return;
      }
      uVar8 = *param_1;
      pCVar9 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar9 == (CVPDataBase *)0x0) {
        pCVar9 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 005ca168 to 005ca16b has its CatchHandler @ 005ca2b8 */
        CVPDataBase_CVPDataBase(pCVar9);
        *(CVPDataBase **)puVar1 = pCVar9;
      }
      iVar2 = CVPDataBase_GetConfigEnvSeVal(pCVar9);
      pCVar9 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
      if (pCVar9 == (CVPDataBase *)0x0) {
        pCVar9 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 005ca190 to 005ca193 has its CatchHandler @ 005ca2b4 */
        CVPDataBase_CVPDataBase(pCVar9);
        *(CVPDataBase **)puVar1 = pCVar9;
      }
      fVar10 = ((float)iVar2 / 100.0) * (float)uVar4;
      iVar2 = CVPDataBase_GetConfigEnvSeVal(pCVar9);
      fVar11 = ((float)iVar2 / 100.0) * (float)uVar5;
      goto LAB_005ca26c;
    }
    uVar8 = *param_1;
    pCVar9 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar9 == (CVPDataBase *)0x0) {
      pCVar9 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 005ca234 to 005ca237 has its CatchHandler @ 005ca2ac */
      CVPDataBase_CVPDataBase(pCVar9);
      *(CVPDataBase **)puVar1 = pCVar9;
    }
    iVar2 = *(int *)(((unsigned char *)pCVar9) + 0xc);
  }
  fVar10 = ((float)iVar2 / 100.0) * (float)uVar4;
  fVar11 = ((float)iVar2 / 100.0) * (float)uVar5;
LAB_005ca26c:
  Lib_SCRISoundManager_changeSEGameVolume(uVar8,(int)fVar10,(int)fVar11,uVar6,uVar7);
  return;
}


static lift_fn_register lift_reg_FUN_005ca0dc(0x4ca0dcUL, (void *)static_cast<void (*)(undefined4 *)>(&FUN_005ca0dc));
