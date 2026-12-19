#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeCommonBackScreen @ 0x4228b4

/* CVPDataBase_removeCommonBackScreen() */

extern "C" void CVPDataBase_removeCommonBackScreen(void)

{
  FSprite *pFVar1;
  FrameWallNode *self;
  ulong uVar2;
  long *plVar3;
  
  self = (FrameWallNode *)FrameWallNode_getInstance();
  uVar2 = (decltype(uVar2))FrameWallNode_getIsSideFunc(self);
  if ((uVar2 & 1) != 0) {
    plVar3 = (long *)FrameWallNode_getInstance();
    lift_icall((void *)(*plVar3 + 0x160), plVar3,1);
  }
  Lib_GameManager_setGameViewMode(0);
  pFVar1 = (decltype(pFVar1))lift_load(&DAT_00c23d58, 0, 8);
  if ((FSprite *)lift_load(&DAT_00c23d58, 0, 8) != (FSprite *)0x0) {
    FSprite_dtor(lift_load_arg(&DAT_00c23d58));
    lift_delete(pFVar1);
  }
  *(uint64_t *)&DAT_00c23d58 = (uint64_t)((FSprite *)0x0);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_removeCommonBackScreen(0x3228b4UL, (void *)static_cast<void (*)()>(&CVPDataBase_removeCommonBackScreen));
