#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addScrollBar @ 0x4b3e28

/* ScrollModule_addScrollBar(unsigned int, float) */

void __thiscall ScrollModule_addScrollBar(ScrollModule *self,uint param_1,float param_2)

{
  FSprite *pFVar1;
  
  *(float *)(((unsigned char *)self) + 0xe8) = param_2 + -22.0;
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b3e64 to 004b3e73 has its CatchHandler @ 004b40ac */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_under01.png");
  *(FSprite **)self = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  FSprite_setScale(*(FSprite **)self,1.0,1.0);
  FSprite_setPosition(*(FSprite **)self,
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * 0.9 * 0.5 + 12.0);
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b3ef0 to 004b3eff has its CatchHandler @ 004b40a8 */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_under02.png");
  *(FSprite **)(((unsigned char *)self) + 0x10) = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x10),1.0,(*(float *)(((unsigned char *)self) + 200) * 0.9) / 12.0);
  FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x10),
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * 0.9 * 0.5);
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b3f78 to 004b3f87 has its CatchHandler @ 004b40a4 */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_under03.png");
  *(FSprite **)(((unsigned char *)self) + 8) = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 8),1.0,1.0);
  FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 8),
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * -0.9 * 0.5);
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b3ff8 to 004b4007 has its CatchHandler @ 004b40a0 */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_bar01.png");
  *(FSprite **)(((unsigned char *)self) + 0x18) = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b402c to 004b403b has its CatchHandler @ 004b409c */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_bar02.png");
  *(FSprite **)(((unsigned char *)self) + 0x20) = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  pFVar1 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 004b4060 to 004b406f has its CatchHandler @ 004b4098 */
  FSprite_FSprite(pFVar1,*(Node **)(((unsigned char *)self) + 0x90),param_1,"winDataCommon/scrl_bar03.png");
  *(FSprite **)(((unsigned char *)self) + 0x28) = pFVar1;
  FSprite_setAnchorPoint(pFVar1,0.0,1.0);
  return;
}


static lift_fn_register lift_reg_ScrollModule_addScrollBar(0x3b3e28UL, (void *)static_cast<void (*)(ScrollModule *, uint, float)>(&ScrollModule_addScrollBar));
