#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BUTTON_DATA @ 0x4acd28

/* WindowManager_BUTTON_DATA_BUTTON_DATA(ScrollModule*, int, char const*, char const*, float,
   float, float, float, WindowManager::SCROLL_BUTTON_TYPE, unsigned int) */

void __thiscall
WindowManager_BUTTON_DATA_BUTTON_DATA(FLabel *param_1_00,undefined8 param_2_00,float param_7,float param_8,BUTTON_DATA *self,
          ScrollModule *param_1,undefined4 param_2,char *param_3,long param_4,uint param_10,
          uint param_11)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  Node *pNVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  FSprite *pFVar5;
  FLabel *this_02;
  long lVar6;
  CSSBPManager *this_03;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  *(undefined2 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = param_2;
  fVar10 = SUB84(param_1_00,0);
  *(float *)(((unsigned char *)self) + 0x34) = fVar10;
  fVar9 = (float)param_2_00;
  *(float *)(((unsigned char *)self) + 0x38) = fVar9;
  *(undefined8 *)(((unsigned char *)self) + 0x14) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x24) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c) = 0;
  *(float *)(((unsigned char *)self) + 0x3c) = param_7;
  *(float *)(((unsigned char *)self) + 0x40) = param_8;
  pNVar4 = (Node *)ScrollModule_getClipNode(param_1);
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_03 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_03 == (CSSBPManager *)0x0) {
    this_03 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004acdc0 to 004acdc3 has its CatchHandler @ 004ad10c */
    CSSBPManager_CSSBPManager(this_03);
    *(CSSBPManager **)puVar3 = this_03;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_03,4);
  this_01 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_00,(char *)0x0,0x100,pNVar4);
  *(StInfoSSAE **)self = this_01;
  CSprSSBP_StInfoSSAE_AddAnime(this_01,param_3,0x100);
  FLabel_setEdgeColor(*(FLabel **)(*(long *)((unsigned char *)self) + 0x8d8),0xe8,0xe8,0xe8);
  FLabel_setSpace(*(FLabel **)(*(long *)((unsigned char *)self) + 0x8d8),1.9);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)self,fVar10 + 20.0,fVar9 + 4.0);
  if ((param_7 <= 0.0) || (param_8 <= 0.0)) {
    CSprSSBP_StInfoSSAE_BindTouch((int)*(undefined8 *)self,0,32.0);
  }
  else {
    ((unsigned char *)self)[8] = (unsigned char)0x1;
    *(uint *)(((unsigned char *)self) + 0xc) = param_10;
    CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)self,0,0,(int)param_7,(int)param_8);
    pFVar5 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004ace90 to 004ace9b has its CatchHandler @ 004ad120 */
    FSprite_FSprite(pFVar5,pNVar4,0xff,
                     ((char **)&PTR_s_winData_btn_01_wait_msg_btn_wait_00b867d0)[(ulong)param_10 * 3]);
    *(FSprite **)(((unsigned char *)self) + 0x10) = pFVar5;
    fVar7 = (float)FSprite_getContentSizeWidth(pFVar5);
    fVar8 = (float)FSprite_getContentSizeHeight(*(FSprite **)(((unsigned char *)self) + 0x10));
    fVar10 = fVar10 + 18.0;
    fVar8 = (fVar8 * 0.5 - (param_8 * 0.5 + fVar9)) + 719.0;
    FSprite_setAnchorPoint(*(FSprite **)(((unsigned char *)self) + 0x10),0.0,1.0);
    FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x10),fVar10 - fVar7,fVar8);
    ScrollModule_addSpriteData(param_1,*(FSprite **)(((unsigned char *)self) + 0x10));
    pFVar5 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004acf28 to 004acf33 has its CatchHandler @ 004ad11c */
    FSprite_FSprite(pFVar5,pNVar4,0xff,
                     ((char **)&PTR_s_winData_btn_01_wait_msg_btn_wait_00b867d8)[(ulong)param_10 * 3]);
    *(FSprite **)(((unsigned char *)self) + 0x18) = pFVar5;
    FSprite_setAnchorPoint(pFVar5,0.0,1.0);
    pFVar5 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x18));
    fVar7 = (float)FSprite_getContentSizeWidth(pFVar5);
    FSprite_setScale(pFVar5,(param_7 + -36.0) / fVar7,1.0);
    FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x18),fVar10,fVar8);
    ScrollModule_addSpriteData(param_1,*(FSprite **)(((unsigned char *)self) + 0x18));
    pFVar5 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004acfa8 to 004acfb3 has its CatchHandler @ 004ad118 */
    FSprite_FSprite(pFVar5,pNVar4,0xff,
                     ((char **)&PTR_s_winData_btn_01_wait_msg_btn_wait_00b867e0)[(ulong)param_10 * 3]);
    *(FSprite **)(((unsigned char *)self) + 0x20) = pFVar5;
    FSprite_setAnchorPoint(pFVar5,0.0,1.0);
    fVar10 = fVar10 + param_7 + -36.0;
    FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x20),fVar10,fVar8);
    ScrollModule_addSpriteData(param_1,*(FSprite **)(((unsigned char *)self) + 0x20));
    uVar1 = param_11 >> 0x10 & 0xff;
    uVar2 = param_11 >> 8 & 0xff;
    if (param_4 != 0) {
      this_02 = (FLabel *)(lift_new(0x90));
                    /* try { // try from 004ad000 to 004ad02f has its CatchHandler @ 004ad108 */
      FLabel_FLabel(param_1_00,param_2_00,this_02,pNVar4,0x100,0x1c,0,0,0,"%s",param_4);
      *(FLabel **)(((unsigned char *)self) + 0x28) = this_02;
      FLabel_setColor(this_02,uVar1,uVar2,param_11 & 0xff);
      FLabel_setPosition(*(FLabel **)(((unsigned char *)self) + 0x28),
                          fVar10 - (float)(int)*(float *)(*(FLabel **)(((unsigned char *)self) + 0x28) + 0x60),
                          fVar9 + 5.0);
      ScrollModule_addFLabel(param_1,*(FLabel **)(((unsigned char *)self) + 0x28));
    }
    if (((*(StInfoSSAE **)self != (StInfoSSAE *)0x0) &&
        (lVar6 = (decltype(lVar6))CSprSSBP_StInfoSSAE_GetFontLabel(*(StInfoSSAE **)self,0), lVar6 != 0)) &&
       (*(FLabel **)(lVar6 + 8) != (FLabel *)0x0)) {
      FLabel_setColor(*(FLabel **)(lVar6 + 8),uVar1,uVar2,param_11 & 0xff);
    }
    if (*(FLabel **)(((unsigned char *)self) + 0x28) != (FLabel *)0x0) {
      FLabel_setColor(*(FLabel **)(((unsigned char *)self) + 0x28),uVar1,uVar2,param_11 & 0xff);
    }
  }
  ScrollModule_addButton(param_1,*(StInfoSSAE **)self);
  return;
}

static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_BUTTON_DATA_3acd28(0x3acd28UL, (void *)static_cast<void (*)(FLabel *, undefined8, float, float, BUTTON_DATA *, ScrollModule *, undefined4, char *, long, uint, uint)>(&WindowManager_BUTTON_DATA_BUTTON_DATA));
