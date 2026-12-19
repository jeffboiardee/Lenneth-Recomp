#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00423938(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_00423938");
// GetSaveDataMain @ 0x4239dc

/* CVPDataBase_GetSaveDataMain(int) */

unsigned long __thiscall CVPDataBase_GetSaveDataMain(CVPDataBase *self,int param_1)

{
  long lVar1;
  undefined *puVar2;
  bool bVar3;
  byte bVar4;
  CVPDataBase *pCVar5;
  int iVar6;
  long lVar7;
  byte *pbVar8;
  long lVar9;
  uint uVar10;
  uint uVar11;
  undefined1 auStack_148 [256];
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  if (param_1 < -0x65) {
    if (param_1 != -999) {
      if (param_1 == -0x66) {
        FUN_00423938(auStack_148,0xffffff9a,"cg/ski03b.dat");
        fine_lib_Lib_FileManager_loadBinary(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90,auStack_148,2);
        puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
        if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
          pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00423a60 to 00423a63 has its CatchHandler @ 00423c7c */
          CVPDataBase_CVPDataBase(pCVar5);
          *(CVPDataBase **)puVar2 = pCVar5;
        }
        uVar11 = 0xffffffff;
        iVar6 = -0x2364;
        pbVar8 = (byte *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90);
        do {
          bVar3 = iVar6 != -1;
          iVar6 = iVar6 + 1;
          uVar11 = *(uint *)(&DAT_009dcda4 + (ulong)(uVar11 & 0xff ^ (uint)*pbVar8) * 4) ^
                   uVar11 >> 8;
          pbVar8 = (byte *)(pbVar8 + 1);
        } while (bVar3);
        bVar4 = Random();
        lVar7 = *(long *)(((unsigned char *)self) + 0x9c0);
        uVar10 = 0x6dc3e1d4;
        goto LAB_00423c20;
      }
LAB_00423b5c:
      if ((-1 < param_1) && (((unsigned char *)self)[(long)param_1 + 0x9c8] != (unsigned char)0x0)) {
        lVar7 = *(long *)(((unsigned char *)self) + 0x9c0) + (long)param_1 * 0x2364;
        goto LAB_00423c48;
      }
      goto LAB_00423c44;
    }
    lVar7 = *(long *)(((unsigned char *)self) + 0x9c0);
    lVar9 = 0xd458;
  }
  else {
    if (param_1 == -0x65) {
      FUN_00423938(auStack_148,0xffffff9b,"cg/ski02b.dat");
      fine_lib_Lib_FileManager_loadBinary(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90,auStack_148,2);
      puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
        pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00423bd0 to 00423bd3 has its CatchHandler @ 00423c74 */
        CVPDataBase_CVPDataBase(pCVar5);
        *(CVPDataBase **)puVar2 = pCVar5;
      }
      uVar11 = 0xffffffff;
      iVar6 = -0x2364;
      pbVar8 = (byte *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90);
      do {
        bVar3 = iVar6 != -1;
        iVar6 = iVar6 + 1;
        uVar11 = *(uint *)(&DAT_009dcda4 + (ulong)(uVar11 & 0xff ^ (uint)*pbVar8) * 4) ^ uVar11 >> 8
        ;
        pbVar8 = (byte *)(pbVar8 + 1);
      } while (bVar3);
      bVar4 = Random();
      lVar7 = *(long *)(((unsigned char *)self) + 0x9c0);
      uVar10 = 0xc992c4f4;
    }
    else {
      if (param_1 != -100) goto LAB_00423b5c;
      FUN_00423938(auStack_148,0xffffff9c,"cg/ski01b.dat");
      fine_lib_Lib_FileManager_loadBinary(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90,auStack_148,2);
      puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
        pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00423b08 to 00423b0b has its CatchHandler @ 00423c78 */
        CVPDataBase_CVPDataBase(pCVar5);
        *(CVPDataBase **)puVar2 = pCVar5;
      }
      uVar11 = 0xffffffff;
      iVar6 = -0x2364;
      pbVar8 = (byte *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8d90);
      do {
        bVar3 = iVar6 != -1;
        iVar6 = iVar6 + 1;
        uVar11 = *(uint *)(&DAT_009dcda4 + (ulong)(uVar11 & 0xff ^ (uint)*pbVar8) * 4) ^ uVar11 >> 8
        ;
        pbVar8 = (byte *)(pbVar8 + 1);
      } while (bVar3);
      bVar4 = Random();
      lVar7 = *(long *)(((unsigned char *)self) + 0x9c0);
      uVar10 = 0x7d8db162;
    }
LAB_00423c20:
    *(byte *)(lVar7 + 0x98e8) = bVar4 & 3;
    if (uVar11 != uVar10) {
LAB_00423c44:
      lVar7 = 0;
      goto LAB_00423c48;
    }
    lVar7 = *(long *)(((unsigned char *)self) + 0x9c0);
    lVar9 = 0x8d90;
  }
  lVar7 = lVar7 + lVar9;
LAB_00423c48:
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar7;
}


static lift_fn_register lift_reg_CVPDataBase_GetSaveDataMain(0x3239dcUL, (void *)static_cast<unsigned long (*)(CVPDataBase *, int)>(&CVPDataBase_GetSaveDataMain));
