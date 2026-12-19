#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x40a93c

/* ss_CustomSprite_draw(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

void __thiscall
ss_CustomSprite_draw(CustomSprite *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  unsigned char RVar1;
  unsigned char CVar2;
  long lVar3;
  undefined *puVar4;
  Ref *this_00;
  GLProgramState *this_01;
  Texture2D *pTVar5;
    alignas(8) unsigned char frame_70[0x18];
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  if ((Ref *)lift_load(&DAT_00c23548, 0, 8) == (Ref *)0x0) {
    this_00 = (Ref *)(lift_new(0x30));
                    /* try { // try from 0040a9a0 to 0040a9a3 has its CatchHandler @ 0040ab18 */
    cocos2d_Ref_Ref(this_00);
    puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
    *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
    *(undefined4 *)(((unsigned char *)this_00) + 0x28) = 0;
    *(undefined **)this_00 = puVar4 + 0x10;
    *(undefined2 *)(((unsigned char *)this_00) + 0x2c) = 1;
    cocos2d_Ref_autorelease(this_00);
    *(uint64_t *)&DAT_00c23548 = (uint64_t)this_00;
    cocos2d_Ref_retain(this_00);
    RVar1 = ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2d];
  }
  else {
    RVar1 = ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2d];
  }
  if (RVar1 == (unsigned char)0x0) {
    ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2c] = (unsigned char)0x1;
    CVar2 = ((unsigned char *)self)[0x4e0];
  }
  else {
    CVar2 = ((unsigned char *)self)[0x4e0];
  }
  if (CVar2 != (unsigned char)0x0) {
    this_01 = (GLProgramState *)cocos2d_Node_getGLProgramState((Node *)self);
    lift_string_lift_string(((lift_string *)frame_70),"u_partblend");
                    /* try { // try from 0040aa18 to 0040aa23 has its CatchHandler @ 0040ab2c */
    cocos2d_GLProgramState_setUniformInt(this_01,(void *)((lift_string *)frame_70),*(int *)(((unsigned char *)self) + 0x4f0));
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
    lift_string_lift_string(((lift_string *)frame_70),"u_selector");
                    /* try { // try from 0040aa48 to 0040aa53 has its CatchHandler @ 0040ab28 */
    cocos2d_GLProgramState_setUniformInt(this_01,(void *)((lift_string *)frame_70),*(int *)(((unsigned char *)self) + 0x4ec));
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
    lift_string_lift_string(((lift_string *)frame_70),"u_alpha");
                    /* try { // try from 0040aa78 to 0040aa83 has its CatchHandler @ 0040ab24 */
    cocos2d_GLProgramState_setUniformFloat(this_01,(void *)((lift_string *)frame_70),*(float *)(((unsigned char *)self) + 0x4e4));
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
    lift_string_lift_string(((lift_string *)frame_70),"u_texture");
                    /* try { // try from 0040aaac to 0040aac3 has its CatchHandler @ 0040ab30 */
    pTVar5 = (Texture2D *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x538), self);
    cocos2d_GLProgramState_setUniformTexture(this_01,(void *)((lift_string *)frame_70),pTVar5);
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
  }
  cocos2d_Sprite_draw((Sprite *)self,param_1,param_2,param_3);
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_draw(0x30a93cUL, (void *)static_cast<void (*)(CustomSprite *, Renderer *, Mat4 *, uint)>(&ss_CustomSprite_draw));
