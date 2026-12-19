#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x428c10

/* CMenuNewGame_Draw() */

void __thiscall CMenuNewGame_Draw(CMenuNewGame *self)

{
  undefined *puVar1;
  ulong uVar2;
  CVPDataBase *this_00;
  CSSBPManager *this_01;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00428c40 to 00428c43 has its CatchHandler @ 00428cbc */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  uVar2 = (decltype(uVar2))CVPDataBase_getIsEndTitleEndFlag(this_00);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  if ((uVar2 & 1) == 0) {
    this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_01 == (CSSBPManager *)0x0) {
      this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00428c70 to 00428c73 has its CatchHandler @ 00428cb8 */
      CSSBPManager_CSSBPManager(this_01);
      *(CSSBPManager **)puVar1 = this_01;
    }
    *(float *)(((unsigned char *)this_01) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) =
         1.0 - *(float *)(((unsigned char *)self) + 0x50);
  }
  return;
}


static lift_fn_register lift_reg_CMenuNewGame_Draw(0x328c10UL, (void *)static_cast<void (*)(CMenuNewGame *)>(&CMenuNewGame_Draw));
