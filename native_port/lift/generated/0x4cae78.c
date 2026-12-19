#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateBattery @ 0x4cae78

/* FrameWallNode_updateBattery(bool, int) */

void __thiscall FrameWallNode_updateBattery(FrameWallNode *self,bool param_1,int param_2)

{
  int iVar1;
  StInfoSSAE *this_00;
  
  if ((((unsigned char *)self)[0x322] != (unsigned char)0x0) && (*(long *)(((unsigned char *)self) + 0x328) != 0)) {
    this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x338));
    if (param_1) {
      if (((unsigned char *)this_00)[0xa1] == (unsigned char)0x0) {
        CSprSSBP_StInfoSSAE_SetDisp(this_00,true);
        CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x338),true);
      }
    }
    else if (((unsigned char *)this_00)[0xa1] != (unsigned char)0x0) {
      CSprSSBP_StInfoSSAE_SetDisp(this_00,false);
    }
    if (99 < param_2) {
      param_2 = 100;
    }
    iVar1 = 100 - (param_2 & (param_2 >> 0x1f ^ 0xffffffffU));
    if (/* NOTE: hand-fixed: byte offset */ *(int *)((unsigned char *)*(StInfoSSAE **)(((unsigned char *)self) + 0x330) + 0x9c) != iVar1) {
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x330),iVar1);
      CSprSSBP_StInfoSSAE_adjustFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x330));
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_FrameWallNode_updateBattery(0x3cae78UL, (void *)static_cast<void (*)(FrameWallNode *, bool, int)>(&FrameWallNode_updateBattery));
