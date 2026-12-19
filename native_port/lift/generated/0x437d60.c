#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDefault @ 0x437d60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionEnv_setDefault() */

void __thiscall CMenuOptionEnv_setDefault(CMenuOptionEnv *self)

{
  undefined *puVar1;
  CVPDataBase *pCVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar2 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar2 == (CVPDataBase *)0x0) {
    pCVar2 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00437d90 to 00437d93 has its CatchHandler @ 00437df8 */
    CVPDataBase_CVPDataBase(pCVar2);
    *(CVPDataBase **)puVar1 = pCVar2;
  }
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009ddf68, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009ddf60, 0, 8);
  *(undefined4 *)(((unsigned char *)pCVar2) + 0x1c) = 2;
  *(undefined8 *)(((unsigned char *)pCVar2) + 0xc) = uVar4;
  *(undefined8 *)(((unsigned char *)pCVar2) + 4) = uVar3;
  *(undefined8 *)(((unsigned char *)pCVar2) + 0x14) = 1;
  pCVar2 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar2 == (CVPDataBase *)0x0) {
    pCVar2 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00437dc8 to 00437dcb has its CatchHandler @ 00437df4 */
    CVPDataBase_CVPDataBase(pCVar2);
    *(CVPDataBase **)puVar1 = pCVar2;
  }
  uVar3 = *(undefined8 *)(((unsigned char *)pCVar2) + 0x10);
  uVar5 = *(undefined8 *)(((unsigned char *)pCVar2) + 0xc);
  uVar4 = *(undefined8 *)(((unsigned char *)pCVar2) + 4);
  *(undefined8 *)(((unsigned char *)self) + 0x28c) = *(undefined8 *)(((unsigned char *)pCVar2) + 0x18);
  *(undefined8 *)(((unsigned char *)self) + 0x284) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x280) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x278) = uVar4;
  return;
}


static lift_fn_register lift_reg_CMenuOptionEnv_setDefault(0x337d60UL, (void *)static_cast<void (*)(CMenuOptionEnv *)>(&CMenuOptionEnv_setDefault));
