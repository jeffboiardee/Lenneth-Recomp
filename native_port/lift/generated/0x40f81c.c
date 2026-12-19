#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_ucvtf(...);
// draw @ 0x40f81c

/* ss_SsEffectRenderParticle_draw(SsEffectRenderer*) */

void __thiscall
ss_SsEffectRenderParticle_draw(SsEffectRenderParticle *self,SsEffectRenderer *param_1)

{
  int iVar1;
  long lVar2;
  CustomSprite *this_00;
  long *plVar3;
  undefined8 *puVar4;
  ulong uVar5;
  long lVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  long lVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  unsigned char SVar13;
  unsigned char SVar14;
  unsigned char SVar15;
  float local_120;
  float fStack_11c;
  undefined8 local_118;
  alignas(8) unsigned char aVStack_110[0x10];
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_b8 [8];
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  if (((*(long *)(((unsigned char *)self) + 0x58) == 0) || (*(long *)(((unsigned char *)self) + 0x60) == 0)) ||
     (*(long *)(*(long *)(((unsigned char *)self) + 0x48) + 0x10) == 0)) goto LAB_0040fbf4;
  ss_IdentityMatrix((float *)&local_100);
  lVar9 = *(long *)(((unsigned char *)param_1) + 0x137a88);
  if (lVar9 != 0) {
    uStack_c8 = *(undefined8 *)(lVar9 + 0xe4);
    uStack_d0 = *(undefined8 *)(lVar9 + 0xdc);
    uStack_d8 = *(undefined8 *)(lVar9 + 0xd4);
    local_e0 = *(undefined8 *)(lVar9 + 0xcc);
    uStack_e8 = *(undefined8 *)(lVar9 + 0xc4);
    uStack_f0 = *(undefined8 *)(lVar9 + 0xbc);
    uStack_f8 = *(undefined8 *)(lVar9 + 0xb4);
    local_100 = *(undefined8 *)(lVar9 + 0xac);
    *(undefined4 *)(((unsigned char *)self) + 0x44) = *(undefined4 *)(*(long *)(((unsigned char *)param_1) + 0x137a70) + 0x44);
  }
  fVar11 = *(float *)(((unsigned char *)self) + 0x78);
  fVar12 = *(float *)(((unsigned char *)self) + 0x7c);
  ss_IdentityMatrix((float *)local_b8);
  ss_TranslationMatrix((float *)local_b8,fVar11,fVar12,0.0);
  ss_MultiplyMatrix((float *)local_b8,(float *)&local_100,(float *)&local_100);
  fVar11 = (float)((double)*(float *)(((unsigned char *)self) + 0x80) * lift_load(&DAT_009ca358, 0, 8) + (double)*(float *)(((unsigned char *)self) + 0xe0))
  ;
  if (fVar11 != 0.0) {
    ss_IdentityMatrix((float *)local_b8);
    ss_Matrix4RotationZ((float *)local_b8,fVar11);
    ss_MultiplyMatrix((float *)local_b8,(float *)&local_100,(float *)&local_100);
  }
  fVar11 = *(float *)(((unsigned char *)self) + 0x90);
  fVar12 = *(float *)(((unsigned char *)self) + 0x94);
  ss_IdentityMatrix((float *)local_b8);
  ss_ScaleMatrix((float *)local_b8,fVar11,fVar12,1.0);
  ss_MultiplyMatrix((float *)local_b8,(float *)&local_100,(float *)&local_100);
  fVar11 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0xab]);
  fVar11 = (fVar11 / 255.0) * *(float *)(((unsigned char *)self) + 0x44);
  if (fVar11 == 0.0) goto LAB_0040fbf4;
  SVar13 = ((unsigned char *)self)[0xa8];
  SVar14 = ((unsigned char *)self)[0xa9];
  SVar15 = ((unsigned char *)self)[0xaa];
  this_00 = (CustomSprite *)SS5Manager_getEffectBuffer(*(SS5Manager **)(((unsigned char *)param_1) + 0x137ae0));
  if (this_00 == (CustomSprite *)0x0) goto LAB_0040fbf4;
  plVar3 = (long *)(*(long **)(((unsigned char *)param_1) + 0x137ae8));
  if (plVar3 != (long *)0x0) {
    lift_icall((void *)(*plVar3 + 0x1f8), plVar3,this_00);
  }
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x160), this_00,1);
  local_b8[0] = *(undefined8 *)(((unsigned char *)self) + 0x78);
                    /* try { // try from 0040f9dc to 0040f9e7 has its CatchHandler @ 0040fc44 */
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x98), this_00,local_b8);
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x90), *(undefined4 *)(((unsigned char *)self) + 0x90),*(undefined4 *)(((unsigned char *)self) + 0x94),this_00);
  cocos2d_Vec3_Vec3((Vec3 *)aVStack_110,0.0,0.0,
                      *(float *)(((unsigned char *)self) + 0xe0) * -57.295776 - *(float *)(((unsigned char *)self) + 0x80));
                    /* try { // try from 0040fa3c to 0040fa5f has its CatchHandler @ 0040fc4c */
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x180), this_00,aVStack_110);
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x530), this_00,*(undefined8 *)(*(long *)(((unsigned char *)self) + 0x48) + 0x10));
                    /* try { // try from 0040fa68 to 0040fa6f has its CatchHandler @ 0040fc40 */
  cocos2d_Rect_Rect((Rect *)local_b8,(Rect *)(*(long *)(((unsigned char *)self) + 0x48) + 0x18));
                    /* try { // try from 0040fa78 to 0040fa83 has its CatchHandler @ 0040fc3c */
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x540), this_00,local_b8);
                    /* try { // try from 0040fa8c to 0040faf7 has its CatchHandler @ 0040fc50 */
  puVar4 = (undefined8 *)lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x5b0), this_00);
  local_118 = *puVar4;
  iVar1 = **(int **)(((unsigned char *)self) + 0x48);
  if (iVar1 == 0) {
    uVar5 = (decltype(uVar5))cocos2d_Texture2D_hasPremultipliedAlpha(*(Texture2D **)(*(int **)(((unsigned char *)self) + 0x48) + 4));
    if ((uVar5 & 1) == 0) {
      uVar8 = 0x302;
    }
    else {
      uVar8 = 1;
    }
    uVar7 = 0x303;
LAB_0040fae0:
    local_118 = CONCAT44(uVar7,uVar8);
  }
  else if (iVar1 == 1) {
    uVar8 = 0x302;
    uVar7 = 1;
    goto LAB_0040fae0;
  }
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x5a8), this_00,&local_118);
  local_120 = *(float *)(*(long *)(((unsigned char *)self) + 0x48) + 8) + 0.5;
  fStack_11c = 1.0 - (*(float *)(*(long *)(((unsigned char *)self) + 0x48) + 0xc) + 0.5);
                    /* try { // try from 0040fb1c to 0040fb27 has its CatchHandler @ 0040fc38 */
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x138), this_00,&local_120);
                    /* try { // try from 0040fb28 to 0040fb2f has its CatchHandler @ 0040fc34 */
  lVar9 = (decltype(lVar9))CustomSprite_getAttributeRef(this_00);
  if (((unsigned char *)param_1)[0x137ad8] != (unsigned char)0x0) {
                    /* try { // try from 0040fb3c to 0040fb3f has its CatchHandler @ 0040fc2c */
    lVar6 = (decltype(lVar6))cocos2d_Director_getInstance();
    fVar12 = *(float *)(lVar6 + 0x188);
    *(ulong *)(lVar9 + 0x10) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar9 + 0x10))) / fVar12,
                  lift_f32lo(*(undefined8 *)(lVar9 + 0x10)) / fVar12);
    *(ulong *)(lVar9 + 0x40) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar9 + 0x40))) / fVar12,
                  lift_f32lo(*(undefined8 *)(lVar9 + 0x40)) / fVar12);
    *(ulong *)(lVar9 + 0x28) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar9 + 0x28))) / fVar12,
                  lift_f32lo(*(undefined8 *)(lVar9 + 0x28)) / fVar12);
    *(ulong *)(lVar9 + 0x58) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(lVar9 + 0x58))) / fVar12,
                  lift_f32lo(*(undefined8 *)(lVar9 + 0x58)) / fVar12);
  }
                    /* try { // try from 0040fb90 to 0040fb97 has its CatchHandler @ 0040fc30 */
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x480), this_00,(long)(fVar11 * 255.0));
  fVar11 = (float)NEON_ucvtf((uint)(byte)SVar13);
  fVar12 = (float)NEON_ucvtf((uint)(byte)SVar14);
  fVar10 = (float)NEON_ucvtf((uint)(byte)SVar15);
                    /* try { // try from 0040fbd0 to 0040fbeb has its CatchHandler @ 0040fc48 */
  cocos2d_Color3B_Color3B((Color3B *)&local_120,(uchar)(int)((fVar11 / 255.0) * 255.0),
             (uchar)(int)((fVar12 / 255.0) * 255.0),(uchar)(int)((fVar10 / 255.0) * 255.0));
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x4b0), this_00,&local_120);
  cocos2d_Vec3_dtor((Vec3 *)aVStack_110);
LAB_0040fbf4:
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_draw(0x30f81cUL, (void *)static_cast<void (*)(SsEffectRenderParticle *, SsEffectRenderer *)>(&ss_SsEffectRenderParticle_draw));
