#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBackButtonXPos @ 0x426ca0

/* CMenuBase_getBackButtonXPos() */

float __thiscall CMenuBase_getBackButtonXPos(CMenuBase *self)

{
  undefined *puVar1;
  FrameWallNode *this_00;
  ulong uVar2;
  CMenuManager *this_01;
  float fVar3;
  float fVar4;
  
  this_00 = (FrameWallNode *)FrameWallNode_getInstance();
  uVar2 = (decltype(uVar2))FrameWallNode_getIsSideFunc(this_00);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  if ((uVar2 & 1) == 0) {
    fVar3 = 1210.0;
  }
  else {
    fVar4 = *(float *)lift_load(&PTR_s_gameViewScale_00bc59c0, 0, 8);
    if (*(long *)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8) == 0) {
      this_01 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00426ce4 to 00426ce7 has its CatchHandler @ 00426d60 */
      CMenuManager_CMenuManager(this_01);
      *(CMenuManager **)puVar1 = this_01;
    }
    uVar2 = (decltype(uVar2))Lib_GameManager_isModeIPhoneX();
    fVar3 = -40.0;
    if ((uVar2 & 1) == 0) {
      fVar3 = 10.0;
    }
    fVar3 = fVar3 + (1.0 / fVar4) *
                    ((*(float *)(*(unsigned char **)&PTR_s_gameViewFullWidth_00bc2b40) + -1280.0) * 0.5 + 1200.0);
  }
  return fVar3;
}

static lift_fn_register lift_reg_CMenuBase_getBackButtonXPos_326ca0(0x326ca0UL, (void *)static_cast<float (*)(CMenuBase *)>(&CMenuBase_getBackButtonXPos));
