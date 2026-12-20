#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4caf14

/* FrameWallNode_init() */
/* Panels around the 16:9 picture (wLeft / wRight / wBot / wTop.png); built only when the screen is not 16:9. */
// NOTE: hand-fixed: the std::string long flag is bit 0 of its first byte (Ghidra read the word as a float, so a short
// string's buffer was freed), and the stsbar_bg sprite calls had lost their receiver.

unsigned long __thiscall FrameWallNode_init(FrameWallNode *self)

{
  undefined4 uVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  ulong uVar5;
  undefined8 uVar6;
  long *plVar7;
  CSprSSBP *pCVar8;
  StInfoSSAE *pSVar9;
  long lVar10;
  CSSBPManager *pCVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
    alignas(8) unsigned char frame_98[0x18];
  float local_80;
  float fStack_7c;
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  uVar5 = (decltype(uVar5))cocos2d_Node_init();
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_gameViewFullWidth_00bc2b40, 0, 8);
  if ((uVar5 & 1) == 0) {
    uVar6 = 0;
    goto LAB_004cb834;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x324) = 0x1;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_gameViewFullHeight_00bc5f48, 0, 8);
  uVar6 = (decltype(uVar6))lift_load(&DAT_009c71f0, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x2f0) = *(undefined4 *)puVar3;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_gameViewOffsetX_00bc2450, 0, 8);
  uVar1 = *(undefined4 *)puVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x2f8) = uVar6;
  *(undefined4 *)(((unsigned char *)self) + 0x2f4) = uVar1;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_gameViewOffsetY_00bc4640, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x300) = *(undefined4 *)puVar3;
  uVar1 = *(undefined4 *)lift_load(&PTR_s_gameViewOffsetRatioY_00bc1c70, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x304) = *(undefined4 *)puVar4;
  *(undefined4 *)(((unsigned char *)self) + 0x308) = uVar1;
  // NOTE: hand-fixed: Size::operator- (0x7322b0) returns the difference in s0/s1, which Ghidra dropped.
  local_80 = *(float *)(((unsigned char *)self) + 0x2f0) - *(float *)(((unsigned char *)self) + 0x2f8);
  fStack_7c = *(float *)(((unsigned char *)self) + 0x2f4) - *(float *)(((unsigned char *)self) + 0x2fc);
  if ((4.0 < local_80) || (4.0 < fStack_7c)) {
    fVar17 = *(float *)(((unsigned char *)self) + 0x308);
    fVar12 = *(float *)(((unsigned char *)self) + 0x2fc);
    fVar14 = local_80 * 0.5;
    fVar16 = fVar14 + *(float *)(((unsigned char *)self) + 0x2f8);
    ((unsigned char *)self)[800] = (unsigned char)0x0;
    if (fVar14 <= 0.0) {
      plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2c0));
      if (plVar7 != (long *)0x0) {
        lift_icall((void *)(*plVar7 + 0x160), plVar7,0);
      }
      plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2c8));
      if (plVar7 != (long *)0x0) {
        lVar10 = *plVar7;
        uVar6 = 0;
LAB_004cb164:
        lift_icall((void *)(lVar10 + 0x160), plVar7,uVar6);
      }
    }
    else {
      fVar15 = *(float *)(((unsigned char *)self) + 0x2f0);
      fVar18 = *(float *)(((unsigned char *)self) + 0x2f4);
      ((unsigned char *)self)[800] = (unsigned char)0x1;
      if (*(long *)(((unsigned char *)self) + 0x2c0) == 0) {
        lift_string_lift_string
                  ((lift_string *
                   )((float *)((char *)frame_98 + 0x0)),"winData/wLeft.png");
                    /* try { // try from 004cb304 to 004cb30f has its CatchHandler @ 004cb8a4 */
        uVar6 = (decltype(uVar6))cocos2d_Sprite_create((void *)((float *)((char *)frame_98 + 0x0)));
        *(undefined8 *)(((unsigned char *)self) + 0x2c0) = uVar6;
        if ((*(unsigned char *)frame_98 & 1) != 0) {
          lift_delete((*((void **)((char *)frame_98 + 0x10))));
          uVar6 = *(undefined8 *)(((unsigned char *)self) + 0x2c0);
        }
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,uVar6);
        plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2c0));
        if ((fVar14 == 0.0) || (fVar18 == 0.0)) {
          lift_icall((void *)(*plVar7 + 0x160), plVar7,0);
          lVar10 = *(long *)(((unsigned char *)self) + 0x2c8);
        }
        else {
          lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_MIDDLE_RIGHT_00bc4a20, 0, 8));
          fVar13 = fVar18 / 1125.0;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c0) + 0x80), *(long **)(((unsigned char *)self) + 0x2c0), fVar13);
          if (fVar13 * 218.0 < fVar14) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c0) + 0x50), *(long **)(((unsigned char *)self) + 0x2c0), fVar14 / 218.0);
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c0) + 0x60), *(long **)(((unsigned char *)self) + 0x2c0), fVar13 * (fVar14 / (fVar13 * 218.0)));
          }
          (*((float *)((char *)frame_98 + 0x4))) = fVar18 * 0.5;
                    /* try { // try from 004cb3ec to 004cb3f3 has its CatchHandler @ 004cb884 */
          (*((float *)((char *)frame_98 + 0x0))) = fVar14;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c0) + 0x98), *(long **)(((unsigned char *)self) + 0x2c0),((float *)((char *)frame_98 + 0x0)));
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c0) + 0x160), *(long **)(((unsigned char *)self) + 0x2c0),1);
          lVar10 = *(long *)(((unsigned char *)self) + 0x2c8);
        }
      }
      else {
        lVar10 = *(long *)(((unsigned char *)self) + 0x2c8);
      }
      if (lVar10 == 0) {
        lift_string_lift_string
                  ((lift_string *
                   )((float *)((char *)frame_98 + 0x0)),"winData/wRight.png");
                    /* try { // try from 004cb030 to 004cb03b has its CatchHandler @ 004cb8a0 */
        uVar6 = (decltype(uVar6))cocos2d_Sprite_create((void *)((float *)((char *)frame_98 + 0x0)));
        *(undefined8 *)(((unsigned char *)self) + 0x2c8) = uVar6;
        fVar15 = fVar15 - fVar16;
        if ((*(unsigned char *)frame_98 & 1) != 0) {
          lift_delete((*((void **)((char *)frame_98 + 0x10))));
          uVar6 = *(undefined8 *)(((unsigned char *)self) + 0x2c8);
        }
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,uVar6);
        plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2c8));
        if ((fVar15 != 0.0) && (fVar18 != 0.0)) {
          lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_MIDDLE_LEFT_00bc31a0, 0, 8));
          fVar13 = fVar18 / 1125.0;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c8) + 0x80), *(long **)(((unsigned char *)self) + 0x2c8), fVar13);
          if (fVar13 * 218.0 < fVar15) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c8) + 0x50), *(long **)(((unsigned char *)self) + 0x2c8), fVar15 / 218.0);
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c8) + 0x60), *(long **)(((unsigned char *)self) + 0x2c8), fVar13 * (fVar15 / (fVar13 * 218.0)));
          }
          (*((float *)((char *)frame_98 + 0x4))) = fVar18 * 0.5;
                    /* try { // try from 004cb118 to 004cb11f has its CatchHandler @ 004cb88c */
          (*((float *)((char *)frame_98 + 0x0))) = fVar16;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2c8) + 0x98), *(long **)(((unsigned char *)self) + 0x2c8),((float *)((char *)frame_98 + 0x0)));
          plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2c8));
          uVar6 = 1;
          lVar10 = *plVar7;
          goto LAB_004cb164;
        }
        lift_icall((void *)(*plVar7 + 0x160), plVar7,0);
      }
    }
    fVar17 = fStack_7c * fVar17;
    *(undefined2 *)(((unsigned char *)self) + 0x321) = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x323) = 0x0;
    if (fVar17 <= 0.0) {
      plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d0));
      if (plVar7 != (long *)0x0) {
        lift_icall((void *)(*plVar7 + 0x160), plVar7,0);
      }
      plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d8));
      if (plVar7 != (long *)0x0) {
        lift_icall((void *)(*plVar7 + 0x160), plVar7,0);
      }
    }
    else {
      fVar12 = fVar17 + fVar12;
      fVar16 = fVar16 - fVar14;
      *(float *)(((unsigned char *)self) + 0x310) = fVar14;
      fVar14 = *(float *)(((unsigned char *)self) + 0x2f4) - fVar12;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x321) = 0x1;
      *(float *)(((unsigned char *)self) + 0x314) = fVar12;
      *(float *)(((unsigned char *)self) + 0x318) = fVar16;
      *(float *)(((unsigned char *)self) + 0x31c) = fVar14;
      if (*(long *)(((unsigned char *)self) + 0x2d0) == 0) {
        lift_string_lift_string
                  ((lift_string *
                   )((float *)((char *)frame_98 + 0x0)),"winData/wBot.png");
                    /* try { // try from 004cb1c4 to 004cb1cf has its CatchHandler @ 004cb89c */
        uVar6 = (decltype(uVar6))cocos2d_Sprite_create((void *)((float *)((char *)frame_98 + 0x0)));
        *(undefined8 *)(((unsigned char *)self) + 0x2d0) = uVar6;
        if ((*(unsigned char *)frame_98 & 1) != 0) {
          lift_delete((*((void **)((char *)frame_98 + 0x10))));
          uVar6 = *(undefined8 *)(((unsigned char *)self) + 0x2d0);
        }
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,uVar6);
        plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d0));
        if ((fVar17 == 0.0) || (fVar16 == 0.0)) {
          lVar10 = *plVar7;
          uVar6 = 0;
        }
        else {
          lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_MIDDLE_TOP_00bc37d0, 0, 8));
          fVar15 = fVar16 / 2732.0;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d0) + 0x80), *(long **)(((unsigned char *)self) + 0x2d0), fVar15);
          if (fVar15 * 128.0 < fVar17) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d0) + 0x60), *(long **)(((unsigned char *)self) + 0x2d0), fVar17 * 0.0078125);
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d0) + 0x50), *(long **)(((unsigned char *)self) + 0x2d0), fVar15 * (fVar17 / (fVar15 * 128.0)));
          }
          (*((float *)((char *)frame_98 + 0x0))) = fVar16 * 0.5;
                    /* try { // try from 004cb2a8 to 004cb2af has its CatchHandler @ 004cb888 */
          (*((float *)((char *)frame_98 + 0x4))) = fVar17;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d0) + 0x98), *(long **)(((unsigned char *)self) + 0x2d0),((float *)((char *)frame_98 + 0x0)));
          plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d0));
          uVar6 = 1;
          lVar10 = *plVar7;
        }
        lift_icall((void *)(lVar10 + 0x160), plVar7,uVar6);
      }
      if (*(long *)(((unsigned char *)self) + 0x2d8) == 0) {
        lift_string_lift_string
                  ((lift_string *
                   )((float *)((char *)frame_98 + 0x0)),"winData/wTop.png");
                    /* try { // try from 004cb478 to 004cb483 has its CatchHandler @ 004cb898 */
        uVar6 = (decltype(uVar6))cocos2d_Sprite_create((void *)((float *)((char *)frame_98 + 0x0)));
        *(undefined8 *)(((unsigned char *)self) + 0x2d8) = uVar6;
        if ((*(unsigned char *)frame_98 & 1) != 0) {
          lift_delete((*((void **)((char *)frame_98 + 0x10))));
          uVar6 = *(undefined8 *)(((unsigned char *)self) + 0x2d8);
        }
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,uVar6);
        plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d8));
        if ((fVar16 == 0.0) || (fVar14 == 0.0)) {
          lVar10 = *plVar7;
          uVar6 = 0;
        }
        else {
          lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_MIDDLE_BOTTOM_00bc0ea8, 0, 8));
          fVar15 = fVar16 / 2732.0;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x80), *(long **)(((unsigned char *)self) + 0x2d8), fVar15);
          if (fVar15 * 384.0 < fVar14) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x60), *(long **)(((unsigned char *)self) + 0x2d8), fVar14 / 384.0);
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x50), *(long **)(((unsigned char *)self) + 0x2d8), fVar15 * (fVar14 / (fVar15 * 384.0)));
          }
          (*((float *)((char *)frame_98 + 0x0))) = fVar16 * 0.5;
                    /* try { // try from 004cb55c to 004cb563 has its CatchHandler @ 004cb880 */
          (*((float *)((char *)frame_98 + 0x4))) = fVar12;
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x98), *(long **)(((unsigned char *)self) + 0x2d8),((float *)((char *)frame_98 + 0x0)));
          plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2d8));
          uVar6 = 1;
          lVar10 = *plVar7;
        }
        lift_icall((void *)(lVar10 + 0x160), plVar7,uVar6);
      }
      fVar12 = *(float *)(((unsigned char *)self) + 0x31c);
      // NOTE: host change: no phone status strip (clock and battery) above the picture on desktop. Its flag (+0x322)
      // stays 0, which updateTopTime and updateBattery check. The original condition is 40.0 <= fVar12.
      constexpr bool kPhoneStatusStrip = false;
      if (kPhoneStatusStrip && 40.0 <= fVar12) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x322) = 0x1;
        lift_string_lift_string
                  ((lift_string *
                   )((float *)((char *)frame_98 + 0x0)),"winData/stsbar_bg.png");
                    /* try { // try from 004cb5b0 to 004cb5b7 has its CatchHandler @ 004cb8a8 */
        plVar7 = (long *)cocos2d_Sprite_create((void *)((float *)((char *)frame_98 + 0x0)));
        *(long **)(((unsigned char *)self) + 0x2e8) = plVar7;
        if ((*(unsigned char *)frame_98 & 1) != 0) {
          lift_delete((*((void **)((char *)frame_98 + 0x10))));
          plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x2e8));
        }
        lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_MIDDLE_TOP_00bc37d0, 0, 8));
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e8) + 0xb8), *(long **)(((unsigned char *)self) + 0x2e8), *(float *)(((unsigned char *)self) + 0x310) + *(float *)(((unsigned char *)self) + 0x318) * 0.5,
                   *(float *)(((unsigned char *)self) + 0x314) + *(float *)(((unsigned char *)self) + 0x31c));
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e8) + 0x50), *(long **)(((unsigned char *)self) + 0x2e8), *(float *)(((unsigned char *)self) + 0x318) / 1280.0);
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x200), self,*(undefined8 *)(((unsigned char *)self) + 0x2e8),1);
        puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
        pCVar11 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (pCVar11 == (CSSBPManager *)0x0) {
          pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004cb664 to 004cb667 has its CatchHandler @ 004cb874 */
          CSSBPManager_CSSBPManager(pCVar11);
          *(CSSBPManager **)puVar3 = pCVar11;
        }
        pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP((int)(intptr_t)pCVar11);
        pSVar9 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar8,"stsbar_time",0,(Node *)self);
        *(StInfoSSAE **)(((unsigned char *)self) + 0x328) = pSVar9;
        if (pSVar9 == (StInfoSSAE *)0x0) goto LAB_004cb830;
        CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"time",0);
        CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x328),0x2789);
        fVar17 = -fVar17;
        CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x328),*(float *)(((unsigned char *)self) + 0x318) * 0.5,
                   (fVar17 - *(float *)(((unsigned char *)self) + 0x31c)) + 15.0);
        FLabel_setDrawType(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x328) + 0x8d8),1);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x328) + 0x8d8),40.0);
        pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
        if (pCVar11 == (CSSBPManager *)0x0) {
          pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004cb70c to 004cb70f has its CatchHandler @ 004cb870 */
          CSSBPManager_CSSBPManager(pCVar11);
          *(CSSBPManager **)puVar3 = pCVar11;
        }
        pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP((int)(intptr_t)pCVar11);
        pSVar9 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar8,"stsbar_batt",0,(Node *)self);
        *(StInfoSSAE **)(((unsigned char *)self) + 0x330) = pSVar9;
        CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"battery",0);
        CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x330),0x2789);
        CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x330),*(float *)(((unsigned char *)self) + 0x318) + -30.0,
                   (fVar17 - *(float *)(((unsigned char *)self) + 0x31c)) + 15.0);
        pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
        if (pCVar11 == (CSSBPManager *)0x0) {
          pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004cb788 to 004cb78b has its CatchHandler @ 004cb86c */
          CSSBPManager_CSSBPManager(pCVar11);
          *(CSSBPManager **)puVar3 = pCVar11;
        }
        pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP((int)(intptr_t)pCVar11);
        pSVar9 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar8,"stsbar_batt_charg",0,(Node *)self);
        *(StInfoSSAE **)(((unsigned char *)self) + 0x338) = pSVar9;
        CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"chage",0);
        CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x338),0x2789);
        CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x338),*(float *)(((unsigned char *)self) + 0x318) + -70.0,
                   (fVar17 - *(float *)(((unsigned char *)self) + 0x31c)) + 15.0);
        CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x338),false);
        fVar12 = *(float *)(((unsigned char *)self) + 0x31c);
      }
      if (84.0 <= fVar12) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x323) = 0x1;
      }
    }
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x160), self,1);
  }
LAB_004cb830:
  uVar6 = 1;
LAB_004cb834:
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar6;
}


static lift_fn_register lift_reg_FrameWallNode_init(0x3caf14UL, (void *)static_cast<unsigned long (*)(FrameWallNode *)>(&FrameWallNode_init));
