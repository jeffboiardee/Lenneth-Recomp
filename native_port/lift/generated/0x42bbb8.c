#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// RecoveryDLCItem @ 0x42bbb8

/* WARNING: Removing unreachable block (ram,0x0042bc00) */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* RecoveryDLCItem() */

undefined8 RecoveryDLCItem(void)

{
  int iVar1;
  undefined *puVar2;
  CDLCItemRecover *pCVar3;
  ulong uVar4;
  StSaveData *self;
  CVPDataBase *pCVar5;
  
  if ((CDLCItemRecover *)lift_load(&DAT_00c23fc8, 0, 8) == (CDLCItemRecover *)0x0) {
    *(uint64_t *)&DAT_00c23fc8 = (uint64_t)(lift_new(0x38));
    *(undefined8 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x18) = 0;
    *(undefined8 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x20) = 0;
    *(undefined8 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x10) = 0;
    *DAT_00c23fc8 = (unsigned char)0x1;
    *(undefined4 *)(lift_load(&DAT_00c23fc8, 0, 8) + 4) = 0;
    *(undefined4 *)(lift_load(&DAT_00c23fc8, 0, 8) + 8) = 0;
    ((unsigned char *)lift_load(&DAT_00c23fc8, 0, 8))[0x10] = (unsigned char)0x0;
    *(undefined4 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0xc) = 0;
    *(undefined4 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x30) = 0;
    *(undefined8 *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x28) = 0;
  }
  CDLCItemRecover_ActionRecover(lift_load_arg(&DAT_00c23fc8));
  pCVar3 = (decltype(pCVar3))lift_load(&DAT_00c23fc8, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  iVar1 = *(int *)(lift_load(&DAT_00c23fc8, 0, 8) + 0x30);
  if (iVar1 == -2) {
    if ((CDLCItemRecover *)lift_load(&DAT_00c23fc8, 0, 8) != (CDLCItemRecover *)0x0) {
      if (((byte)((unsigned char *)lift_load(&DAT_00c23fc8, 0, 8))[0x10] & 1) != 0) {
        lift_delete(*(void **)(lift_load(&DAT_00c23fc8, 0, 8) + 0x20));
      }
      lift_delete(pCVar3);
    }
    *(uint64_t *)&DAT_00c23fc8 = (uint64_t)((CDLCItemRecover *)0x0);
    return 0xfffffffe;
  }
  if (iVar1 != 1) {
    if (iVar1 != -1) {
      return 0;
    }
    if ((CDLCItemRecover *)lift_load(&DAT_00c23fc8, 0, 8) != (CDLCItemRecover *)0x0) {
      if (((byte)((unsigned char *)lift_load(&DAT_00c23fc8, 0, 8))[0x10] & 1) != 0) {
        lift_delete(*(void **)(lift_load(&DAT_00c23fc8, 0, 8) + 0x20));
      }
      lift_delete(pCVar3);
    }
    *(uint64_t *)&DAT_00c23fc8 = (uint64_t)((CDLCItemRecover *)0x0);
    return 0xffffffff;
  }
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bc9c to 0042bc9f has its CatchHandler @ 0042be14 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar2 = pCVar5;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar5,9);
  if ((uVar4 & 1) == 0) {
    pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar5 == (CVPDataBase *)0x0) {
      pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bcc8 to 0042bccb has its CatchHandler @ 0042be00 */
      CVPDataBase_CVPDataBase(pCVar5);
      *(CVPDataBase **)puVar2 = pCVar5;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar5,8);
    if ((uVar4 & 1) != 0) goto LAB_0042bce0;
  }
  else {
LAB_0042bce0:
    pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar5 == (CVPDataBase *)0x0) {
      pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bcf4 to 0042bcf7 has its CatchHandler @ 0042be08 */
      CVPDataBase_CVPDataBase(pCVar5);
      *(CVPDataBase **)puVar2 = pCVar5;
    }
    CVPDataBase_SetCheatEnable(pCVar5,0x40,1);
  }
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bd20 to 0042bd23 has its CatchHandler @ 0042be10 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar2 = pCVar5;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar5,10);
  if ((uVar4 & 1) == 0) {
    pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar5 == (CVPDataBase *)0x0) {
      pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bd4c to 0042bd4f has its CatchHandler @ 0042bdfc */
      CVPDataBase_CVPDataBase(pCVar5);
      *(CVPDataBase **)puVar2 = pCVar5;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar5,8);
    if ((uVar4 & 1) == 0) goto LAB_0042bd90;
  }
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042bd78 to 0042bd7b has its CatchHandler @ 0042be04 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar2 = pCVar5;
  }
  CVPDataBase_SetCheatEnable(pCVar5,0x80,1);
LAB_0042bd90:
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  if (*(long *)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8) == 0) {
    self = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 0042bdac to 0042bdaf has its CatchHandler @ 0042be0c */
    CVPSystemData_StSaveData_StSaveData(self);
    *(StSaveData **)puVar2 = self;
  }
  CVPSystemData_Save();
  pCVar3 = (decltype(pCVar3))lift_load(&DAT_00c23fc8, 0, 8);
  if ((CDLCItemRecover *)lift_load(&DAT_00c23fc8, 0, 8) != (CDLCItemRecover *)0x0) {
    if (((byte)((unsigned char *)lift_load(&DAT_00c23fc8, 0, 8))[0x10] & 1) != 0) {
      lift_delete(*(void **)(lift_load(&DAT_00c23fc8, 0, 8) + 0x20));
    }
    lift_delete(pCVar3);
  }
  *(uint64_t *)&DAT_00c23fc8 = (uint64_t)((CDLCItemRecover *)0x0);
  return 1;
}


static lift_fn_register lift_reg_RecoveryDLCItem(0x32bbb8UL, (void *)static_cast<undefined8 (*)()>(&RecoveryDLCItem));
