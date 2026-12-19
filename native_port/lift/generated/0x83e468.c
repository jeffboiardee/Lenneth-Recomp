#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createStatsLabel @ 0x83e468

/* cocos2d_Director_createStatsLabel() */

void __thiscall cocos2d_Director_createStatsLabel(Director *self)

{
  float fVar1;
  float fVar2;
  lift_string *pbVar3;
  long lVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined4 uVar7;
  lift_string *pbVar8;
  long *plVar9;
  ulong uVar10;
  Image *this_00;
  Texture2D *pTVar11;
  Director *pDVar12;
  Ref *pRVar13;
  long *plVar14;
  TextureCache *pTVar15;
  int iVar16;
  float fVar17;
  undefined8 local_d0;
    alignas(8) unsigned char frame_c8[0x18];
    alignas(8) unsigned char frame_b0[0x18];
    alignas(8) unsigned char frame_98[0x18];
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  lift_string_lift_string(((lift_string *)frame_80),"00.0");
                    /* try { // try from 0083e4a8 to 0083e4b7 has its CatchHandler @ 0083eb88 */
  lift_string_lift_string(((lift_string *)frame_98),"000");
                    /* try { // try from 0083e4b8 to 0083e4c7 has its CatchHandler @ 0083eb78 */
  lift_string_lift_string(((lift_string *)frame_b0),"00000");
  if (*(long **)(((unsigned char *)self) + 0x118) != (long *)0x0) {
                    /* try { // try from 0083e4d8 to 0083e5ab has its CatchHandler @ 0083eba0 */
    pbVar8 = (lift_string *)
             lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x118) + 0x548), *(long **)(((unsigned char *)self) + 0x118));
    if (((lift_string *)frame_80) != pbVar8) {
      uVar10 = *(ulong *)(((unsigned char *)pbVar8) + 8);
      pbVar3 = *(lift_string **)
                (((unsigned char *)pbVar8) + 0x10);
      if ((*(unsigned char *)pbVar8 & 1) == 0) {
        pbVar3 = (lift_string *)(((unsigned char *)pbVar8) + 1);
        uVar10 = (ulong)(*(unsigned char *)pbVar8 >> 1);
      }
      lift_string_assign(((lift_string *)frame_80),(char *)pbVar3,uVar10);
    }
    pbVar8 = (lift_string *)
             lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x120) + 0x548), *(long **)(((unsigned char *)self) + 0x120));
    if (((lift_string *)frame_98) != pbVar8) {
      uVar10 = *(ulong *)(((unsigned char *)pbVar8) + 8);
      pbVar3 = *(lift_string **)
                (((unsigned char *)pbVar8) + 0x10);
      if ((*(unsigned char *)pbVar8 & 1) == 0) {
        pbVar3 = (lift_string *)(((unsigned char *)pbVar8) + 1);
        uVar10 = (ulong)(*(unsigned char *)pbVar8 >> 1);
      }
      lift_string_assign(((lift_string *)frame_98),(char *)pbVar3,uVar10);
    }
    pbVar8 = (lift_string *)
             lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x128) + 0x548), *(long **)(((unsigned char *)self) + 0x128));
    if (((lift_string *)frame_b0) != pbVar8) {
      uVar10 = *(ulong *)(((unsigned char *)pbVar8) + 8);
      pbVar3 = *(lift_string **)
                (((unsigned char *)pbVar8) + 0x10);
      if ((*(unsigned char *)pbVar8 & 1) == 0) {
        pbVar3 = (lift_string *)(((unsigned char *)pbVar8) + 1);
        uVar10 = (ulong)(*(unsigned char *)pbVar8 >> 1);
      }
      lift_string_assign(((lift_string *)frame_b0),(char *)pbVar3,uVar10);
    }
    if (*(Ref **)(((unsigned char *)self) + 0x118) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x118));
      *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
    }
    if (*(Ref **)(((unsigned char *)self) + 0x120) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x120));
      *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
    }
    if (*(Ref **)(((unsigned char *)self) + 0x128) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x128));
      *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
    }
    pTVar15 = (TextureCache *)(*(TextureCache **)(((unsigned char *)self) + 0xf8));
                    /* try { // try from 0083e5b4 to 0083e5c3 has its CatchHandler @ 0083eb70 */
    lift_string_lift_string
              ((lift_string *)
               ((undefined8 *)((char *)frame_c8 + 0x0)),"/cc_fps_images");
                    /* try { // try from 0083e5c4 to 0083e5cf has its CatchHandler @ 0083eb30 */
    cocos2d_TextureCache_removeTextureForKey(pTVar15,(void *)((undefined8 *)((char *)frame_c8 + 0x0)));
    if (((*((undefined8 *)((char *)frame_c8 + 0x0))) & 1) != 0) {
      lift_delete((*((void **)((char *)frame_c8 + 0x10))));
    }
                    /* try { // try from 0083e5e0 to 0083e5ef has its CatchHandler @ 0083eba0 */
    plVar9 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar9 + 0x10), (void *)plVar9);
  }
                    /* try { // try from 0083e5f0 to 0083e5ff has its CatchHandler @ 0083eb9c */
  uVar7 = (decltype(uVar7))cocos2d_Texture2D_getDefaultAlphaPixelFormat();
  cocos2d_Texture2D_setDefaultAlphaPixelFormat(8);
                    /* try { // try from 0083e600 to 0083e603 has its CatchHandler @ 0083eb74 */
  uVar10 = (decltype(uVar10))cc_fps_images_len();
  this_00 = (Image *)(lift_new(0x158));
  if (this_00 != (Image *)0x0) {
                    /* try { // try from 0083e620 to 0083e627 has its CatchHandler @ 0083eb10 */
    cocos2d_Image_Image(this_00);
  }
                    /* try { // try from 0083e62c to 0083e63b has its CatchHandler @ 0083eb98 */
  uVar10 = (decltype(uVar10))cocos2d_Image_initWithImageData(this_00,lift_load(&PTR_cc_fps_images_png_00bc2bc0, 0, 8),uVar10 & 0xffffffff);
  if ((uVar10 & 1) == 0) {
    if (this_00 != (Image *)0x0) {
                    /* try { // try from 0083e898 to 0083e89f has its CatchHandler @ 0083eb98 */
      cocos2d_Ref_release((Ref *)this_00);
    }
    goto LAB_0083ea40;
  }
  pTVar15 = (TextureCache *)(*(TextureCache **)(((unsigned char *)self) + 0xf8));
                    /* try { // try from 0083e644 to 0083e653 has its CatchHandler @ 0083eb0c */
  lift_string_lift_string
            ((lift_string *)
             ((undefined8 *)((char *)frame_c8 + 0x0)),"/cc_fps_images");
                    /* try { // try from 0083e654 to 0083e663 has its CatchHandler @ 0083eb08 */
  pTVar11 = (Texture2D *)cocos2d_TextureCache_addImage(pTVar15,this_00,(void *)((undefined8 *)((char *)frame_c8 + 0x0)));
  if (((byte)(*((undefined8 *)((char *)frame_c8 + 0x0)))._0_1_ & 1) != 0) {
    lift_delete((*((void **)((char *)frame_c8 + 0x10))));
  }
  if (this_00 != (Image *)0x0) {
                    /* try { // try from 0083e67c to 0083e683 has its CatchHandler @ 0083eb98 */
    cocos2d_Ref_release((Ref *)this_00);
  }
  puVar6 = (decltype(puVar6))lift_load(&PTR_vtable_00bc5ad0, 0, 8);
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    pDVar12 = (Director *)(lift_new(0x1c0));
    if (pDVar12 != (Director *)0x0) {
                    /* try { // try from 0083e6b0 to 0083e6b7 has its CatchHandler @ 0083eae8 */
      cocos2d_Director_Director(pDVar12);
      *(undefined **)pDVar12 = puVar6 + 0x10;
      ((unsigned char *)pDVar12)[0x1b8] = (unsigned char)0x0;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)pDVar12;
                    /* try { // try from 0083e6d0 to 0083e7cf has its CatchHandler @ 0083eba4 */
    lift_icall((void *)(*(long *)((unsigned char *)pDVar12) + 0x10), pDVar12);
  }
  fVar17 = *(float *)(lift_load(&DAT_00d875d8, 0, 8) + 0x188);
  pRVar13 = (Ref *)cocos2d_LabelAtlas_create();
  *(Ref **)(((unsigned char *)self) + 0x118) = pRVar13;
  cocos2d_Ref_retain(pRVar13);
  cocos2d_AtlasNode_setIgnoreContentScaleFactor(*(AtlasNode **)(((unsigned char *)self) + 0x118),true);
  cocos2d_LabelAtlas_initWithString(*(LabelAtlas **)(((unsigned char *)self) + 0x118),(void *)((lift_string *)frame_80),pTVar11,0xc,0x20,0x2e);
  fVar17 = (1.0 / fVar17) * 0.5;
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x118) + 0x80), *(long **)(((unsigned char *)self) + 0x118), fVar17);
  pRVar13 = (Ref *)cocos2d_LabelAtlas_create();
  *(Ref **)(((unsigned char *)self) + 0x120) = pRVar13;
  cocos2d_Ref_retain(pRVar13);
  cocos2d_AtlasNode_setIgnoreContentScaleFactor(*(AtlasNode **)(((unsigned char *)self) + 0x120),true);
  cocos2d_LabelAtlas_initWithString(*(LabelAtlas **)(((unsigned char *)self) + 0x120),(void *)((lift_string *)frame_98),pTVar11,0xc,0x20,0x2e);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x120) + 0x80), *(long **)(((unsigned char *)self) + 0x120), fVar17);
  pRVar13 = (Ref *)cocos2d_LabelAtlas_create();
  *(Ref **)(((unsigned char *)self) + 0x128) = pRVar13;
  cocos2d_Ref_retain(pRVar13);
  cocos2d_AtlasNode_setIgnoreContentScaleFactor(*(AtlasNode **)(((unsigned char *)self) + 0x128),true);
  cocos2d_LabelAtlas_initWithString(*(LabelAtlas **)(((unsigned char *)self) + 0x128),(void *)((lift_string *)frame_b0),pTVar11,0xc,0x20,0x2e);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x128) + 0x80), *(long **)(((unsigned char *)self) + 0x128), fVar17);
  cocos2d_Texture2D_setDefaultAlphaPixelFormat(uVar7);
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    pDVar12 = (Director *)(lift_new(0x1c0));
    if (pDVar12 != (Director *)0x0) {
                    /* try { // try from 0083e7f0 to 0083e7f7 has its CatchHandler @ 0083ead4 */
      cocos2d_Director_Director(pDVar12);
      *(undefined **)pDVar12 = puVar6 + 0x10;
      ((unsigned char *)pDVar12)[0x1b8] = (unsigned char)0x0;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)pDVar12;
                    /* try { // try from 0083e810 to 0083e817 has its CatchHandler @ 0083eaec */
    lift_icall((void *)(*(long *)((unsigned char *)pDVar12) + 0x10), pDVar12);
  }
  fVar17 = *(float *)(lift_load(&DAT_00d875d8, 0, 8) + 0x188);
  plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x128));
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    pDVar12 = (Director *)(lift_new(0x1c0));
    if (pDVar12 != (Director *)0x0) {
                    /* try { // try from 0083e840 to 0083e847 has its CatchHandler @ 0083eac0 */
      cocos2d_Director_Director(pDVar12);
      *(undefined **)pDVar12 = puVar6 + 0x10;
      ((unsigned char *)pDVar12)[0x1b8] = (unsigned char)0x0;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)pDVar12;
                    /* try { // try from 0083e860 to 0083e88b has its CatchHandler @ 0083eb04 */
    lift_icall((void *)(*(long *)((unsigned char *)pDVar12) + 0x10), pDVar12);
  }
  puVar5 = (decltype(puVar5))lift_load(&PTR_ZERO_00bc1870, 0, 8);
  if (*(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0) == (long *)0x0) {
    fVar2 = *(float *)lift_load(&PTR_ZERO_00bc1870, 0, 8);
    fVar1 = *(float *)((*(unsigned char **)&PTR_ZERO_00bc1870) + 4);
    local_d0 = *(undefined8 *)lift_load(&PTR_ZERO_00bc1870, 0, 8);
  }
  else {
    lift_icall((void *)(**(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0) + 0x98), &local_d0);
    fVar1 = (*(uint32_t *)((char *)&local_d0 + 4));
    fVar2 = lift_f32lo((uint64_t)(local_d0));
  }
  iVar16 = (int)((22.0 / fVar17) * 0.5);
  (*((undefined8 *)((char *)frame_c8 + 0x0))) = CONCAT44(fVar1 + (float)(iVar16 << 1),fVar2 + 0.0);
                    /* try { // try from 0083e8e4 to 0083e8ef has its CatchHandler @ 0083eb00 */
  lift_icall((void *)(*plVar9 + 0x98), plVar9,((undefined8 *)((char *)frame_c8 + 0x0)));
  plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x120));
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    pDVar12 = (Director *)(lift_new(0x1c0));
    if (pDVar12 != (Director *)0x0) {
                    /* try { // try from 0083e934 to 0083e93b has its CatchHandler @ 0083eabc */
      cocos2d_Director_Director(pDVar12);
      *(undefined **)pDVar12 = puVar6 + 0x10;
      ((unsigned char *)pDVar12)[0x1b8] = (unsigned char)0x0;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)pDVar12;
                    /* try { // try from 0083e954 to 0083e95b has its CatchHandler @ 0083eafc */
    lift_icall((void *)(*(long *)((unsigned char *)pDVar12) + 0x10), pDVar12);
    plVar14 = (long *)(*(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0));
    if (plVar14 == (long *)0x0) goto LAB_0083e968;
LAB_0083e904:
                    /* try { // try from 0083e90c to 0083e913 has its CatchHandler @ 0083eafc */
    lift_icall((void *)(*plVar14 + 0x98), &local_d0);
    fVar2 = (*(uint32_t *)((char *)&local_d0 + 4));
    fVar17 = lift_f32lo((uint64_t)(local_d0));
  }
  else {
    plVar14 = (long *)(*(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0));
    if (plVar14 != (long *)0x0) goto LAB_0083e904;
LAB_0083e968:
    fVar17 = *(float *)puVar5;
    fVar2 = *(float *)(puVar5 + 4);
    local_d0 = *(undefined8 *)puVar5;
  }
  (*((undefined8 *)((char *)frame_c8 + 0x0))) = CONCAT44(fVar2 + (float)iVar16,fVar17 + 0.0);
                    /* try { // try from 0083e994 to 0083e99f has its CatchHandler @ 0083eaf8 */
  lift_icall((void *)(*plVar9 + 0x98), plVar9,((undefined8 *)((char *)frame_c8 + 0x0)));
  plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x118));
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    pDVar12 = (Director *)(lift_new(0x1c0));
    if (pDVar12 != (Director *)0x0) {
                    /* try { // try from 0083e9e4 to 0083e9eb has its CatchHandler @ 0083eab8 */
      cocos2d_Director_Director(pDVar12);
      *(undefined **)pDVar12 = puVar6 + 0x10;
      ((unsigned char *)pDVar12)[0x1b8] = (unsigned char)0x0;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)pDVar12;
                    /* try { // try from 0083ea04 to 0083ea0b has its CatchHandler @ 0083eaf4 */
    lift_icall((void *)(*(long *)((unsigned char *)pDVar12) + 0x10), pDVar12);
    plVar14 = (long *)(*(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0));
    if (plVar14 == (long *)0x0) goto LAB_0083ea18;
LAB_0083e9b4:
                    /* try { // try from 0083e9bc to 0083e9c3 has its CatchHandler @ 0083eaf4 */
    lift_icall((void *)(*plVar14 + 0x98), &local_d0);
  }
  else {
    plVar14 = (long *)(*(long **)(lift_load(&DAT_00d875d8, 0, 8) + 0xf0));
    if (plVar14 != (long *)0x0) goto LAB_0083e9b4;
LAB_0083ea18:
    local_d0 = *(undefined8 *)puVar5;
  }
  (*((undefined8 *)((char *)frame_c8 + 0x0))) = CONCAT44(lift_f32hi((uint64_t)(local_d0)) + 0.0,lift_f32lo((uint64_t)(local_d0)) + 0.0);
                    /* try { // try from 0083ea34 to 0083ea3f has its CatchHandler @ 0083eaf0 */
  lift_icall((void *)(*plVar9 + 0x98), plVar9,((undefined8 *)((char *)frame_c8 + 0x0)));
LAB_0083ea40:
  if (((byte)((unsigned char *)frame_b0)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_b0 + 0x10))));
  }
  if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_98 + 0x10))));
  }
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_createStatsLabel(0x73e468UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_createStatsLabel));
