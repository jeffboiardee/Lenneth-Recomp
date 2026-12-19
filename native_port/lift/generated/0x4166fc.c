#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x4166fc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* VpspCocosDispFrameBufferSprite_create(bool) */

Sprite * VpspCocosDispFrameBufferSprite_create__0x4166fc(bool param_1)

{
  undefined *puVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  long lVar8;
  Texture2D *self;
  void *pvVar9;
  ulong uVar10;
  long lVar11;
  Sprite *this_00;
  ulong uVar12;
  alignas(8) unsigned char aRStack_a0[0x10];
  undefined8 local_90;
  undefined8 uStack_88;
  alignas(8) unsigned char aSStack_80[0x8];
  long local_78;
  
  lVar8 = tpidr_el0;
  local_78 = *(long *)(lVar8 + 0x28);
  lVar11 = *(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  iVar3 = *(int *)(lVar11 + 0x10);
  iVar5 = *(int *)(lVar11 + 0x14);
  uVar4 = *(uint *)(lVar11 + 0x18);
  uVar6 = *(uint *)(lVar11 + 0x1c);
  cocos2d_Size_Size((Size *)aSStack_80);
  self = (Texture2D *)(lift_new(0x70));
                    /* try { // try from 0041675c to 0041675f has its CatchHandler @ 004169e8 */
  cocos2d_Texture2D_Texture2D(self);
  uVar7 = iVar5 * iVar3;
  if (param_1) {
    if (uVar7 == 0) {
      uVar10 = 0;
      pvVar9 = (void *)0x0;
    }
    else {
      uVar10 = (ulong)uVar7 * 3;
      pvVar9 = (decltype(pvVar9))lift_new(uVar10);
      uVar12 = 0;
      do {
                    /* try { // try from 00416784 to 00416787 has its CatchHandler @ 004169f8 */
        cocos2d_Color3B_Color3B((Color3B *)((long)pvVar9 + uVar12));
        uVar12 = uVar12 + 3;
      } while (uVar10 != uVar12);
    }
                    /* try { // try from 004167d0 to 004167ef has its CatchHandler @ 004169dc */
    uVar10 = (decltype(uVar10))cocos2d_Texture2D_initWithData(self,pvVar9,uVar10,3,iVar3,iVar5,(Size *)aSStack_80);
    bVar2 = (uVar10 & 1) == 0;
    if (bVar2) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Texture2D *)0x0;
    }
    if (pvVar9 != (void *)0x0) {
      lift_delete(pvVar9);
    }
  }
  else {
    if (uVar7 == 0) {
      uVar10 = 0;
      pvVar9 = (void *)0x0;
    }
    else {
      uVar10 = (ulong)uVar7 * 4;
      pvVar9 = (decltype(pvVar9))lift_new(uVar10);
      uVar12 = 0;
      do {
                    /* try { // try from 004167b4 to 004167b7 has its CatchHandler @ 004169f4 */
        cocos2d_Color4B_Color4B((Color4B *)((long)pvVar9 + uVar12));
        uVar12 = uVar12 + 4;
      } while (uVar10 != uVar12);
    }
                    /* try { // try from 00416834 to 00416853 has its CatchHandler @ 004169d0 */
    uVar10 = (decltype(uVar10))cocos2d_Texture2D_initWithData(self,pvVar9,uVar10,2,iVar3,iVar5,(Size *)aSStack_80);
    bVar2 = (uVar10 & 1) == 0;
    if (bVar2) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Texture2D *)0x0;
    }
    if (pvVar9 != (void *)0x0) {
      lift_delete(pvVar9);
    }
  }
  if (!bVar2) {
    local_90 = (decltype(local_90))lift_load(&_DAT_009ca830, 0, 8);
    uStack_88 = (decltype(uStack_88))lift_load(&_UNK_009ca838, 0, 8);
    cocos2d_Texture2D_setTexParameters(self,(_TexParams *)&local_90);
    this_00 = (Sprite *)(lift_new(0x4e0));
                    /* try { // try from 004168b0 to 004168b3 has its CatchHandler @ 004169c4 */
    cocos2d_Sprite_Sprite(this_00);
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc14b0) + 0x638;
    *(undefined **)this_00 = (*(unsigned char **)&PTR_vtable_00bc14b0) + 0x10;
    *(undefined **)(((unsigned char *)this_00) + 0x2c0) = puVar1;
    cocos2d_Rect_Rect((Rect *)aRStack_a0,0.0,0.0,(float)uVar4,(float)uVar6);
                    /* try { // try from 004168f4 to 00416903 has its CatchHandler @ 004169c0 */
    uVar10 = lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x5c8), this_00,self,(Rect *)aRStack_a0);
    if ((uVar10 & 1) != 0) {
      cocos2d_Ref_autorelease((Ref *)this_00);
      lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0xb8), 0,0x44340000,this_00);
      lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x90), 1280.0 / (float)uVar4,720.0 / (float)uVar6,this_00);
      lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x138), this_00,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
      goto LAB_00416980;
    }
    lift_icall((void *)(*(long *)((unsigned char *)this_00) + 8), this_00);
  }
  this_00 = (Sprite *)0x0;
LAB_00416980:
  if (*(long *)(lVar8 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return this_00;
}


static lift_fn_register lift_reg_VpspCocosDispFrameBufferSprite_create(0x3166fcUL, (void *)static_cast<Sprite * (*)(bool)>(&VpspCocosDispFrameBufferSprite_create__0x4166fc));
