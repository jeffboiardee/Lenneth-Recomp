#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createCommonBackScreen @ 0x4226d4

/* CVPDataBase_createCommonBackScreen(unsigned int) */

void CVPDataBase_createCommonBackScreen(uint param_1)

{
  FrameWallNode *pFVar1;
  ulong uVar2;
  long *plVar3;
  FSprite *pFVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  if ((FSprite *)lift_load(&DAT_00c23d58, 0, 8) != (FSprite *)0x0) {
    pFVar1 = (FrameWallNode *)FrameWallNode_getInstance();
    uVar2 = (decltype(uVar2))FrameWallNode_getIsSideFunc(pFVar1);
    if ((uVar2 & 1) != 0) {
      plVar3 = (long *)FrameWallNode_getInstance();
      lift_icall((void *)(*plVar3 + 0x160), plVar3,1);
    }
    Lib_GameManager_setGameViewMode(0);
    pFVar4 = (decltype(pFVar4))lift_load(&DAT_00c23d58, 0, 8);
    if ((FSprite *)lift_load(&DAT_00c23d58, 0, 8) != (FSprite *)0x0) {
      FSprite_dtor(lift_load_arg(&DAT_00c23d58));
      lift_delete(pFVar4);
    }
    *(uint64_t *)&DAT_00c23d58 = (uint64_t)((FSprite *)0x0);
  }
  pFVar4 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 00422750 to 0042275f has its CatchHandler @ 004228a0 */
  FSprite_FSprite(pFVar4,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),0x1ff,"winData/camp_bg.png");
  *(uint64_t *)&DAT_00c23d58 = (uint64_t)pFVar4;
  Lib_GameManager_setGameViewMode(1);
  pFVar1 = (FrameWallNode *)FrameWallNode_getInstance();
  uVar2 = (decltype(uVar2))FrameWallNode_getIsSideFunc(pFVar1);
  if ((uVar2 & 1) == 0) {
    FSprite_setPosition(lift_load_arg(&DAT_00c23d58),640.0,360.0);
    fVar5 = 0.52545154;
    fVar7 = 0.64;
  }
  else {
    fVar5 = *(float *)lift_load(&PTR_s_gameViewFullWidth_00bc2b40, 0, 8);
    fVar7 = 1.0 / *(float *)lift_load(&PTR_s_gameViewScale_00bc59c0, 0, 8);
    fVar6 = *(float *)lift_load(&PTR_s_gameViewFullHeight_00bc5f48, 0, 8);
    FSprite_setPosition(lift_load_arg(&DAT_00c23d58),640.0,
               fVar7 * 720.0 * 0.5 - fVar7 * *(float *)lift_load(&PTR_s_gameViewOffsetY_00bc4640, 0, 8));
    fVar5 = fVar7 * (fVar5 / 2436.0);
    fVar7 = fVar7 * (fVar6 / 1125.0);
  }
  // NOTE: hand-fixed: Ghidra dropped the FSprite receiver (x0 = DAT_00c23d58) and the opacity 0xff (0x322840..0x32284c).
  FSprite_setScale(lift_load_arg(&DAT_00c23d58),fVar5,fVar7);
  FSprite_setOpacity(lift_load_arg(&DAT_00c23d58),(uchar)0xff);
  FSprite_setVisible(lift_load_arg(&DAT_00c23d58),true);
  pFVar1 = (FrameWallNode *)FrameWallNode_getInstance();
  uVar2 = (decltype(uVar2))FrameWallNode_getIsSideFunc(pFVar1);
  if ((uVar2 & 1) == 0) {
    return;
  }
  plVar3 = (long *)FrameWallNode_getInstance();
                    /* WARNING: Could not recover jumptable at 0x00422888. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar3 + 0x160), plVar3,0);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_createCommonBackScreen(0x3226d4UL, (void *)static_cast<void (*)(uint)>(&CVPDataBase_createCommonBackScreen));
