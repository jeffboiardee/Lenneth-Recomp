#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateButton @ 0x4ada94

/* WindowManager_ButtonDataMgr_updateButton() */

undefined4 __thiscall WindowManager_ButtonDataMgr_updateButton(ButtonDataMgr *self)

{
  bool bVar1;
  long lVar2;
  long lVar3;
  ScrollModule *this_00;
  uint uVar4;
  unsigned char BVar5;
  int iVar6;
  byte bVar7;
  undefined *puVar8;
  uint uVar9;
  uint uVar10;
  ulong uVar11;
  undefined8 *puVar12;
  ulong uVar13;
  FSprite *this_01;
  char *pcVar14;
  long lVar15;
  long lVar16;
  int iVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  
  if (*(long *)self == 0) {
    return 0xffffffff;
  }
  lVar15 = *(long *)(((unsigned char *)self) + 8);
  if (lVar15 == *(long *)(((unsigned char *)self) + 0x10)) {
    return 0xffffffff;
  }
  uVar4 = *(uint *)(((unsigned char *)self) + 0x2c);
  BVar5 = ((unsigned char *)self)[0x30];
  uVar11 = 0;
  uVar13 = 1;
  do {
    uVar11 = (decltype(uVar11))CSprSSBP_StInfoSSAE_IsTouch(*(StInfoSSAE **)(lVar15 + uVar11 * 0x48),(StSprVec *)0x0)
    ;
    puVar8 = (decltype(puVar8))lift_load(&PTR_s_pInstance_00bbfe18, 0, 8);
    if ((uVar11 & 1) != 0) {
      iVar17 = 0;
      bVar7 = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x0;
      goto LAB_004add44;
    }
    lVar15 = *(long *)(((unsigned char *)self) + 8);
    bVar1 = uVar13 < (ulong)((*(long *)(((unsigned char *)self) + 0x10) - lVar15 >> 3) * -0x71c71c71c71c71c7);
    uVar11 = uVar13;
    uVar13 = (ulong)((int)uVar13 + 1);
  } while (bVar1);
  if (*(long *)lift_load(&PTR_s_pInstance_00bbfe18, 0, 8) == 0) {
    puVar12 = (undefined8 *)(lift_new(0x3c));
    puVar12[1] = (undefined8)(0);
    *puVar12 = (undefined8)(0);
    puVar12[3] = (undefined8)(0);
    puVar12[2] = (undefined8)(0);
    puVar12[5] = (undefined8)(0);
    puVar12[4] = (undefined8)(0);
    *(undefined8 *)((long)puVar12 + 0x34) = 0;
    *(undefined8 *)((long)puVar12 + 0x2c) = 0;
    *(undefined8 **)puVar8 = puVar12;
  }
  uVar9 = (decltype(uVar9))CJoyPad_IsRepeat(0);
  if (*(long *)puVar8 == 0) {
    puVar12 = (undefined8 *)(lift_new(0x3c));
    puVar12[1] = (undefined8)(0);
    *puVar12 = (undefined8)(0);
    puVar12[3] = (undefined8)(0);
    puVar12[2] = (undefined8)(0);
    puVar12[5] = (undefined8)(0);
    puVar12[4] = (undefined8)(0);
    *(undefined8 *)((long)puVar12 + 0x34) = 0;
    *(undefined8 *)((long)puVar12 + 0x2c) = 0;
    *(undefined8 **)puVar8 = puVar12;
  }
  uVar10 = (decltype(uVar10))CJoyPad_IsRepeat(2);
  iVar17 = *(int *)(((unsigned char *)self) + 0x2c);
  iVar6 = (uVar10 & 1) - (uVar9 & 1);
  if (iVar6 == 0) {
    if (-1 < iVar17) {
      if (*(long *)puVar8 == 0) {
        puVar12 = (undefined8 *)(lift_new(0x3c));
        puVar12[1] = (undefined8)(0);
        *puVar12 = (undefined8)(0);
        puVar12[3] = (undefined8)(0);
        puVar12[2] = (undefined8)(0);
        puVar12[5] = (undefined8)(0);
        puVar12[4] = (undefined8)(0);
        *(undefined8 *)((long)puVar12 + 0x34) = 0;
        *(undefined8 *)((long)puVar12 + 0x2c) = 0;
        *(undefined8 **)puVar8 = puVar12;
      }
      uVar11 = (decltype(uVar11))CJoyPad_IsTrig(5);
      if ((uVar11 & 1) != 0) {
        iVar17 = 1;
        bVar7 = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x1;
        goto LAB_004add44;
      }
      if (*(long *)puVar8 == 0) {
        puVar12 = (undefined8 *)(lift_new(0x3c));
        puVar12[1] = (undefined8)(0);
        *puVar12 = (undefined8)(0);
        puVar12[3] = (undefined8)(0);
        puVar12[2] = (undefined8)(0);
        puVar12[5] = (undefined8)(0);
        puVar12[4] = (undefined8)(0);
        *(undefined8 *)((long)puVar12 + 0x34) = 0;
        *(undefined8 *)((long)puVar12 + 0x2c) = 0;
        *(undefined8 **)puVar8 = puVar12;
      }
      uVar11 = (decltype(uVar11))CJoyPad_IsRelease(5);
      if ((uVar11 & 1) != 0) {
        bVar7 = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x1;
        iVar17 = 3;
        goto LAB_004add44;
      }
      if (*(long *)puVar8 == 0) {
        puVar12 = (undefined8 *)(lift_new(0x3c));
        puVar12[1] = (undefined8)(0);
        *puVar12 = (undefined8)(0);
        puVar12[3] = (undefined8)(0);
        puVar12[2] = (undefined8)(0);
        puVar12[5] = (undefined8)(0);
        puVar12[4] = (undefined8)(0);
        *(undefined8 *)((long)puVar12 + 0x34) = 0;
        *(undefined8 *)((long)puVar12 + 0x2c) = 0;
        *(undefined8 **)puVar8 = puVar12;
      }
      uVar11 = (decltype(uVar11))CJoyPad_IsPush(5);
      if ((uVar11 & 1) != 0) {
        bVar7 = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x1;
        iVar17 = 2;
        goto LAB_004add44;
      }
    }
  }
  else {
    uVar9 = 0;
    if (-1 < iVar17) {
      uVar9 = iVar6 + iVar17;
    }
    if ((int)uVar9 < 0) {
      uVar9 = 0;
    }
    else {
      lVar15 = (*(long *)(((unsigned char *)self) + 0x10) - *(long *)(((unsigned char *)self) + 8) >> 3) * -0x71c71c71c71c71c7;
      if (lVar15 - 1U < (ulong)(long)(int)uVar9) {
        uVar9 = (int)lVar15 - 1;
      }
    }
    *(uint *)(((unsigned char *)self) + 0x2c) = uVar9;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x1;
    if (uVar4 != uVar9) {
      CMenuManager_SoundPlay(2);
      if (-1 < *(int *)(((unsigned char *)self) + 0x2c)) {
        this_00 = (ScrollModule *)(*(ScrollModule **)self);
        lVar15 = *(long *)(((unsigned char *)self) + 8) + (long)*(int *)(((unsigned char *)self) + 0x2c) * 0x48;
        fVar20 = (719.0 - *(float *)(((unsigned char *)this_00) + 0xc0)) + *(float *)(((unsigned char *)this_00) + 200) * -0.5;
        fVar18 = *(float *)(lVar15 + 0x40);
        fVar19 = *(float *)(lVar15 + 0x38) - *(float *)(((unsigned char *)this_00) + 0xdc);
        fVar21 = fVar20 + 30.0;
        if (fVar21 <= fVar19) {
          fVar21 = fVar19 + fVar18;
          fVar20 = *(float *)(((unsigned char *)this_00) + 200) + fVar20 + -30.0;
          fVar19 = 0.0;
          if (fVar20 <= fVar21) {
            fVar19 = fVar21 - fVar20;
          }
        }
        else {
          fVar19 = fVar19 - fVar21;
        }
        ScrollModule_setControllerAutoScroll(this_00,fVar19,fVar18 * 0.25);
      }
      iVar17 = 0;
      bVar7 = 1;
      goto LAB_004add44;
    }
  }
  iVar17 = 0;
  bVar7 = 0;
LAB_004add44:
  ScrollModule_autoControllerScrollUpdate(*(ScrollModule **)self);
  ScrollModule_update(*(ScrollModule **)self);
  lVar15 = *(long *)(((unsigned char *)self) + 8);
  if (0 < (int)((ulong)(*(long *)(((unsigned char *)self) + 0x10) - lVar15) >> 3) * 0x38e38e39) {
    lVar16 = 0;
    uVar11 = 0;
    do {
      lVar2 = lVar15 + lVar16;
      if ((*(int *)(lVar2 + 0xc) != 2) &&
         ((uVar13 = (decltype(uVar13))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(lVar15 + lVar16)),
          (uVar13 & 1) != 0 || ((iVar17 == 3 && (uVar11 == *(uint *)(((unsigned char *)self) + 0x2c))))))) {
        CMenuManager_SoundPlay(0);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x0;
        *(undefined4 *)(((unsigned char *)self) + 0x2c) = 0xffffffff;
        return *(undefined4 *)(lVar15 + lVar16 + 0x30);
      }
      uVar13 = (decltype(uVar13))ScrollModule_isScroll(*(ScrollModule **)self);
      if ((((((uVar13 & 1) != 0) && (((unsigned char *)self)[0x30] == (unsigned char)0x0)) ||
           ((uVar13 = (decltype(uVar13))CSprSSBP_StInfoSSAE_IsTouch(*(StInfoSSAE **)(lVar15 + lVar16),(StSprVec *)0x0),
            (uVar13 & 1) == 0 && (((unsigned char *)self)[0x30] == (unsigned char)0x0)))) ||
          (((BVar5 != (unsigned char)0x0 && (((unsigned char *)self)[0x30] == (unsigned char)0x0)) ||
           (((ulong)uVar4 * 0x48 == lVar16 && (uVar4 != *(uint *)(((unsigned char *)self) + 0x2c))))))) &&
         ((lVar3 = lVar15 + lVar16, *(char *)(lVar3 + 8) != '\0' &&
          ((*(char *)(lVar3 + 9) != '\0' || (((unsigned char *)self)[0x30] != (unsigned char)0x0)))))) {
        *(undefined1 *)(lVar3 + 9) = 0;
        if (*(int *)(lVar2 + 0xc) == 2) {
          lVar3 = lVar15 + lVar16;
          FSprite_changeTexture(*(FSprite **)(lVar3 + 0x10),"winData/btn/03_none/msg_btn_none_l.png");
          FSprite_changeTexture(*(FSprite **)(lVar3 + 0x18),"winData/btn/03_none/msg_btn_none_c.png");
          this_01 = (FSprite *)(*(FSprite **)(lVar3 + 0x20));
          pcVar14 = (char *)("winData/btn/03_none/msg_btn_none_r.png");
        }
        else {
          if (*(int *)(lVar2 + 0xc) != 0) goto LAB_004adf10;
          lVar3 = lVar15 + lVar16;
          FSprite_changeTexture(*(FSprite **)(lVar3 + 0x10),"winData/btn/01_wait/msg_btn_wait_l.png");
          FSprite_changeTexture(*(FSprite **)(lVar3 + 0x18),"winData/btn/01_wait/msg_btn_wait_c.png");
          this_01 = (FSprite *)(*(FSprite **)(lVar3 + 0x20));
          pcVar14 = (char *)("winData/btn/01_wait/msg_btn_wait_r.png");
        }
        FSprite_changeTexture(this_01,pcVar14);
      }
LAB_004adf10:
      uVar13 = (decltype(uVar13))CSprSSBP_StInfoSSAE_IsTriggered(*(StInfoSSAE **)(lVar15 + lVar16));
      if (((((uVar13 & 1) != 0) ||
           (((bool)(bVar7 | iVar17 != 0) && (uVar11 == *(uint *)(((unsigned char *)self) + 0x2c))))) &&
          (lVar3 = lVar15 + lVar16, *(char *)(lVar3 + 8) != '\0')) && (*(char *)(lVar3 + 9) == '\0')
         ) {
        *(undefined1 *)(lVar3 + 9) = 1;
        if ((*(int *)(lVar2 + 0xc) == 2) || (*(int *)(lVar2 + 0xc) == 0)) {
          lVar15 = lVar15 + lVar16;
          FSprite_changeTexture(*(FSprite **)(lVar15 + 0x10),"winData/btn/02_select/msg_btn_sel_l.png");
          FSprite_changeTexture(*(FSprite **)(lVar15 + 0x18),"winData/btn/02_select/msg_btn_sel_c.png");
          FSprite_changeTexture(*(FSprite **)(lVar15 + 0x20),"winData/btn/02_select/msg_btn_sel_r.png");
        }
      }
      lVar15 = *(long *)(((unsigned char *)self) + 8);
      uVar11 = uVar11 + 1;
      lVar16 = lVar16 + 0x48;
    } while ((long)uVar11 <
             (long)((int)((ulong)(*(long *)(((unsigned char *)self) + 0x10) - lVar15) >> 3) * 0x38e38e39));
  }
  return 0xffffffff;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_updateButton(0x3ada94UL, (void *)static_cast<undefined4 (*)(ButtonDataMgr *)>(&WindowManager_ButtonDataMgr_updateButton));
