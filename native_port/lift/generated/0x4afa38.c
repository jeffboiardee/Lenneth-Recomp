#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// set @ 0x4afa38

/* WindowManager_WindowFace_set(int, cocos2d::Node*) */

void __thiscall WindowManager_WindowFace_set(WindowFace *self,int param_1,Node *param_2)

{
  long lVar1;
  undefined *puVar2;
  long *plVar3;
  Image *this_00;
  ulong uVar4;
  Texture2D *this_01;
  long lVar5;
  void *extraout_x1;
  uint uVar6;
  ulong local_78;
  undefined8 local_70;
  void *local_68;
  uchar *local_60 [2];
  void *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  plVar3 = (long *)(*(long **)self);
  if (plVar3 != (long *)0x0) {
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    lift_icall((void *)(*plVar3 + 0x268), plVar3,1);
    *(undefined8 *)self = 0;
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_faceNames_00bc40c8, 0, 8);
  uVar6 = (uint)((long)param_1 + -0xce3);
  if (uVar6 < 0xcf) {
    lift_string_lift_string
              ((lift_string *)
               local_60,*(char **)((*(unsigned char **)&PTR_s_faceNames_00bc40c8) + ((long)param_1 + -0xce3) * 8));
                    /* try { // try from 004afab8 to 004afac3 has its CatchHandler @ 004afc30 */
    fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)local_60,extraout_x1);
    if (((ulong)local_60[0] & 1) != 0) {
      lift_delete(local_50);
    }
  }
  else {
    local_70 = 0;
    local_68 = (void *)0x0;
    local_78 = 0;
  }
                    /* try { // try from 004afad4 to 004afadb has its CatchHandler @ 004afc4c */
  plVar3 = (long *)cocos2d_Sprite_create((void *)&local_78);
  *(long **)self = plVar3;
  if (plVar3 == (long *)0x0) {
                    /* try { // try from 004afae4 to 004afaeb has its CatchHandler @ 004afc48 */
    this_00 = (Image *)(lift_new(0x158));
                    /* try { // try from 004afaf0 to 004afaf3 has its CatchHandler @ 004afc18 */
    cocos2d_Image_Image(this_00);
                    /* try { // try from 004afaf4 to 004afaff has its CatchHandler @ 004afc48 */
    uVar4 = (decltype(uVar4))cocos2d_Image_initWithImageFile(this_00,(void *)&local_78);
    if ((uVar4 & 1) == 0) {
      local_60[0] = (uchar *)0x0;
                    /* try { // try from 004afb48 to 004afb6b has its CatchHandler @ 004afc08 */
      if ((uVar6 < 0xcf) &&
         (lVar5 = Lib_FileManager_loadBinaryMalloc
                            (local_60,*(undefined8 *)(puVar2 + (long)(int)uVar6 * 8),1),
         local_60[0] != (uchar *)0x0)) {
        if ((lVar5 != 0) &&
           (uVar4 = (decltype(uVar4))cocos2d_Image_initWithImageData(this_00,local_60[0],lVar5), (uVar4 & 1) != 0))
        goto LAB_004afb04;
        free(local_60[0]);
        lVar5 = *(long *)this_00;
        local_60[0] = (uchar *)0x0;
      }
      else {
        lVar5 = *(long *)this_00;
      }
      lift_icall((void *)(lVar5 + 8), this_00);
LAB_004afb98:
      plVar3 = (long *)(*(long **)self);
    }
    else {
LAB_004afb04:
                    /* try { // try from 004afb04 to 004afb0b has its CatchHandler @ 004afc44 */
      this_01 = (Texture2D *)(lift_new(0x70));
                    /* try { // try from 004afb10 to 004afb13 has its CatchHandler @ 004afc0c */
      cocos2d_Texture2D_Texture2D(this_01);
                    /* try { // try from 004afb14 to 004afb2b has its CatchHandler @ 004afc44 */
      uVar4 = (decltype(uVar4))cocos2d_Texture2D_initWithImage(this_01,this_00);
      if ((uVar4 & 1) == 0) goto LAB_004afb98;
      plVar3 = (long *)cocos2d_Sprite_createWithTexture(this_01);
      *(long **)self = plVar3;
    }
    if (plVar3 == (long *)0x0) goto LAB_004afbcc;
  }
                    /* try { // try from 004afba8 to 004afbcb has its CatchHandler @ 004afc4c */
  lift_icall((void *)(*plVar3 + 0x160), plVar3,0);
  if (param_2 != (Node *)0x0) {
    lift_icall((void *)(*(long *)((unsigned char *)param_2) + 0x200), param_2,*(undefined8 *)self,0x2000);
  }
LAB_004afbcc:
  if ((local_78 & 1) != 0) {
    lift_delete(local_68);
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowFace_set(0x3afa38UL, (void *)static_cast<void (*)(WindowFace *, int, Node *)>(&WindowManager_WindowFace_set));
