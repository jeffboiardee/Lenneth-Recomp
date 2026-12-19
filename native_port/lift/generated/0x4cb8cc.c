#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004cbae4(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8);
// setMapSprite @ 0x4cb8cc

/* FrameWallNode_setMapSprite(int, float, float, float, float, float) */

void __thiscall
FrameWallNode_setMapSprite(FrameWallNode *self,int param_1,float param_2,float param_3,float param_4,float param_5,
          float param_6)

{
  long lVar1;
  undefined *puVar2;
  int iVar3;
  char *pcVar4;
  undefined8 uVar5;
  long *plVar6;
  long lVar7;
  CVPDataBase *this_00;
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x2e0) != 0) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x270), self,*(long *)(((unsigned char *)self) + 0x2e0),1);
    *(undefined8 *)(((unsigned char *)self) + 0x2e0) = 0;
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004cb958 to 004cb95b has its CatchHandler @ 004cbab4 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar2 = this_00;
  }
  iVar3 = CVPDataBase_getMapID(this_00,param_1);
  if (0xb < iVar3) {
    pcVar4 = (char *)(operator_new__(0x400));
    FUN_004cbae4(pcVar4,0x400,"cg/mn%d.png",iVar3);
    lift_string_lift_string
              ((lift_string *)
               ((float *)((char *)frame_80 + 0x0)),pcVar4);
                    /* try { // try from 004cb9a4 to 004cb9af has its CatchHandler @ 004cbac0 */
    uVar5 = (decltype(uVar5))cocos2d_Sprite_create((void *)((float *)((char *)frame_80 + 0x0)));
    *(undefined8 *)(((unsigned char *)self) + 0x2e0) = uVar5;
    if (((uint)(*((float *)((char *)frame_80 + 0x0))) & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
      uVar5 = *(undefined8 *)(((unsigned char *)self) + 0x2e0);
    }
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x200), self,uVar5,1);
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x2e0));
    if ((param_4 == 0.0) || (param_5 == 0.0)) {
      lVar7 = *plVar6;
      uVar5 = 0;
    }
    else {
      lift_icall((void *)(*plVar6 + 0x138), plVar6,lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8));
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e0) + 0x80), param_6 / 96.0);
      (*((float *)((char *)frame_80 + 0x0))) = param_2 + 20.0;
      (*((float *)((char *)frame_80 + 0x4))) = param_3 + 4.0;
                    /* try { // try from 004cba40 to 004cba47 has its CatchHandler @ 004cbaa8 */
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e0) + 0x98), *(long **)(((unsigned char *)self) + 0x2e0),((float *)((char *)frame_80 + 0x0)));
      plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x2e0));
      uVar5 = 1;
      lVar7 = *plVar6;
    }
    lift_icall((void *)(lVar7 + 0x160), plVar6,uVar5);
    operator_delete__(pcVar4);
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FrameWallNode_setMapSprite(0x3cb8ccUL, (void *)static_cast<void (*)(FrameWallNode *, int, float, float, float, float, float)>(&FrameWallNode_setMapSprite));
