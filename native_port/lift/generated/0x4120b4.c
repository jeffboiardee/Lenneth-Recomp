#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawSprite @ 0x4120b4

/* ss_SsEffectRenderV2_drawSprite(SsCellValue*, SsPoint2, SsPoint2, float, float,
   ss::SsTColor<float>, ss::SsRenderBlendType::_enum) */

void ss_SsEffectRenderV2_drawSprite(float param_1_00,float param_2,undefined8 param_3,undefined8 param_4,float param_5,
               float param_6,long param_1,int *param_8,float *param_9)

{
  float fVar1;
  long lVar2;
  CustomSprite *self;
  long *plVar3;
  undefined8 *puVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float local_f8;
  float fStack_f4;
  undefined8 local_f0;
  undefined8 local_e8 [2];
  alignas(8) unsigned char aVStack_d8[0x10];
  float afStack_c8 [16];
  long local_88;
  
  lVar2 = tpidr_el0;
  local_88 = *(long *)(lVar2 + 0x28);
  if (param_8[0x10] == -1) goto LAB_004123f0;
  ss_IdentityMatrix(afStack_c8);
  if (*(long *)(param_1 + 0x90) == 0) {
    fVar10 = 1.0;
  }
  else {
    fVar10 = (float)*(int *)(*(long *)(param_1 + 0x90) + 0x570) / 255.0;
  }
  fVar10 = fVar10 * ((float)(uint)(int)(param_9[3] * 255.0) / 255.0);
  if (fVar10 == 0.0) goto LAB_004123f0;
  fVar11 = *param_9;
  fVar12 = param_9[1];
  fVar13 = param_9[2];
  self = (CustomSprite *)SS5Manager_getEffectBuffer(*(SS5Manager **)(param_1 + 0x98));
  if (self == (CustomSprite *)0x0) goto LAB_004123f0;
  plVar3 = (long *)(*(long **)(param_1 + 0x90));
  if (plVar3 != (long *)0x0) {
    lift_icall((void *)(*plVar3 + 0x1f8), plVar3,self);
  }
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x160), self,1);
  local_e8[0] = CONCAT44(param_2 * lift_f32hi((uint64_t)(*(undefined8 *)(param_1 + 0x50))),
                         param_1_00 * lift_f32lo(*(undefined8 *)(param_1 + 0x50)));
                    /* try { // try from 004121cc to 004121d7 has its CatchHandler @ 00412444 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x98), self,local_e8);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x90), param_3,param_4,self);
  cocos2d_Vec3_Vec3((Vec3 *)aVStack_d8,0.0,0.0,param_6 * -57.295776 - param_5);
                    /* try { // try from 00412228 to 00412247 has its CatchHandler @ 0041244c */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x180), self,aVStack_d8);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x530), self,*(undefined8 *)(param_8 + 4));
                    /* try { // try from 0041224c to 00412253 has its CatchHandler @ 00412440 */
  cocos2d_Rect_Rect((Rect *)local_e8,(Rect *)(param_8 + 6));
                    /* try { // try from 0041225c to 00412267 has its CatchHandler @ 0041243c */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x540), self,local_e8);
                    /* try { // try from 00412270 to 004122d7 has its CatchHandler @ 00412450 */
  puVar4 = (undefined8 *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5b0), self);
  local_f0 = *puVar4;
  if (*param_8 == 0) {
    uVar5 = (decltype(uVar5))cocos2d_Texture2D_hasPremultipliedAlpha(*(Texture2D **)(param_8 + 4));
    if ((uVar5 & 1) == 0) {
      uVar9 = 0x302;
    }
    else {
      uVar9 = 1;
    }
    uVar8 = 0x303;
LAB_004122c0:
    local_f0 = CONCAT44(uVar8,uVar9);
  }
  else if (*param_8 == 1) {
    uVar9 = 0x302;
    uVar8 = 1;
    goto LAB_004122c0;
  }
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5a8), self,&local_f0);
  local_f8 = (float)param_8[2] + 0.5;
  fStack_f4 = 1.0 - ((float)param_8[3] + 0.5);
                    /* try { // try from 004122fc to 00412307 has its CatchHandler @ 00412438 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x138), self,&local_f8);
                    /* try { // try from 00412308 to 0041230f has its CatchHandler @ 00412434 */
  lVar6 = (decltype(lVar6))CustomSprite_getAttributeRef(self);
  if (*(char *)(param_1 + 0x89) != '\0') {
                    /* try { // try from 0041231c to 0041231f has its CatchHandler @ 0041242c */
    lVar7 = (decltype(lVar7))cocos2d_Director_getInstance();
    fVar1 = *(float *)(lVar7 + 0x188);
    *(ulong *)(lVar6 + 0x10) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar6 + 0x10))) / fVar1,
                  lift_f32lo(*(undefined8 *)(lVar6 + 0x10)) / fVar1);
    *(ulong *)(lVar6 + 0x40) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar6 + 0x40))) / fVar1,
                  lift_f32lo(*(undefined8 *)(lVar6 + 0x40)) / fVar1);
    *(ulong *)(lVar6 + 0x28) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar6 + 0x28))) / fVar1,
                  lift_f32lo(*(undefined8 *)(lVar6 + 0x28)) / fVar1);
    *(ulong *)(lVar6 + 0x58) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar6 + 0x58))) / fVar1,
                  lift_f32lo(*(undefined8 *)(lVar6 + 0x58)) / fVar1);
  }
                    /* try { // try from 00412370 to 00412377 has its CatchHandler @ 00412430 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x480), self,(long)(fVar10 * 255.0));
                    /* try { // try from 004123cc to 004123e7 has its CatchHandler @ 00412448 */
  cocos2d_Color3B_Color3B((Color3B *)&local_f8,(uchar)(int)(((float)(uint)(int)(fVar11 * 255.0) / 255.0) * 255.0)
             ,(uchar)(int)(((float)(uint)(int)(fVar12 * 255.0) / 255.0) * 255.0),
             (uchar)(int)(((float)(uint)(int)(fVar13 * 255.0) / 255.0) * 255.0));
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4b0), self,&local_f8);
  cocos2d_Vec3_dtor((Vec3 *)aVStack_d8);
LAB_004123f0:
  if (*(long *)(lVar2 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_drawSprite(0x3120b4UL, (void *)static_cast<void (*)(float, float, undefined8, undefined8, float, float, long, int *, float *)>(&ss_SsEffectRenderV2_drawSprite));
