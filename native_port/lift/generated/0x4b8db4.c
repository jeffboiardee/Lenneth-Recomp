#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CommonDialogWindowBase @ 0x4b8db4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CommonDialogWindowBase_CommonDialogWindowBase(cocos2d::Node*, float, float, float, float,
   unsigned int, int) */

void __thiscall
CommonDialogWindowBase_CommonDialogWindowBase(CommonDialogWindowBase *self,Node *param_1,float param_2,float param_3,float param_4,
          float param_5,uint param_6,int param_7)

{
  long lVar1;
  undefined *puVar2;
  Node *this_00;
  Director *this_01;
  TextureCache *this_02;
  Texture2D *pTVar3;
  long *plVar4;
  ScissorNode *this_03;
  undefined8 *puVar5;
  undefined8 *puVar6;
  float fVar7;
  undefined8 uVar8;
  undefined8 local_90;
  undefined8 uStack_88;
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  *(undefined4 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(CommonDialogWindowBase **)(((unsigned char *)self) + 0x50) = (CommonDialogWindowBase *)(((unsigned char *)self) + 0x78);
  *(undefined2 *)(((unsigned char *)self) + 0x48) = 0x100;
  uVar8 = (decltype(uVar8))NEON_fmov(0x3f800000,4);
  *(undefined4 *)(((unsigned char *)self) + 0x74) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = uVar8;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(CommonDialogWindowBase **)(((unsigned char *)self) + 0x58) = (CommonDialogWindowBase *)(((unsigned char *)self) + 0x178);
  *(undefined2 *)(((unsigned char *)self) + 0x70) = 0;
  *(CommonDialogWindowBase **)(((unsigned char *)self) + 8) = (CommonDialogWindowBase *)(((unsigned char *)self) + 0x50);
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x88));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x90) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0xa8));
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 200));
  *(unsigned char *)((char *)((unsigned char *)self) + 0xd0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0xe8));
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x108));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x110) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x128));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x130) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x148));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x150) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x168));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x170) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x188));
  ((unsigned char *)self)[400] = (unsigned char)0x0;
  *(int *)(((unsigned char *)self) + 0x198) = param_7;
  *(Node **)(((unsigned char *)self) + 0x10) = param_1;
  this_00 = (Node *)(lift_new(0x2c0));
                    /* try { // try from 004b8ef0 to 004b8ef3 has its CatchHandler @ 004b9504 */
  cocos2d_Node_Node(this_00);
  *(Node **)(((unsigned char *)self) + 0x18) = this_00;
  *(uint *)(((unsigned char *)self) + 0x44) = param_6;
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x200), *(long **)(((unsigned char *)self) + 0x10),this_00,param_6);
  puVar2 = (decltype(puVar2))lift_load(&PTR_cornerNameTable_00bc4ee8, 0, 8);
  puVar5 = (undefined8 *)**(undefined8 **)(((unsigned char *)self) + 8);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)(((unsigned char *)puVar2) + (long)*(int *)(((unsigned char *)self) + 0x198) * 0x20)
            );
                    /* try { // try from 004b8f38 to 004b8f3f has its CatchHandler @ 004b94e8 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  *puVar5 = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),*puVar5,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 8)));
                    /* try { // try from 004b8f84 to 004b8f8f has its CatchHandler @ 004b94e4 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[4] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[4];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 0x10)));
                    /* try { // try from 004b8fd4 to 004b8fdf has its CatchHandler @ 004b94e0 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[8] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[8];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 0x18)));
                    /* try { // try from 004b9024 to 004b902f has its CatchHandler @ 004b94dc */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[0xc] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[0xc];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  puVar2 = (decltype(puVar2))lift_load(&PTR_lineNameTable_00bc57d0, 0, 8);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)(((unsigned char *)puVar2) + (long)*(int *)(((unsigned char *)self) + 0x198) * 0x20));
                    /* try { // try from 004b9078 to 004b9083 has its CatchHandler @ 004b94d8 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[0x10] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[0x10];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 8)));
                    /* try { // try from 004b90c8 to 004b90d3 has its CatchHandler @ 004b94d4 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[0x14] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[0x14];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 0x18)));
                    /* try { // try from 004b9118 to 004b9123 has its CatchHandler @ 004b94d0 */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[0x18] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[0x18];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  lift_string_lift_string
            (((lift_string *)frame_80),*(char **)((unsigned char *)puVar2 + ((long)*(int *)(((unsigned char *)self) + 0x198) << 5 | 0x10)));
                    /* try { // try from 004b9168 to 004b9173 has its CatchHandler @ 004b94cc */
  uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
  puVar5[0x1c] = (undefined8)(uVar8);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
    uVar8 = puVar5[0x1c];
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),uVar8,3);
  puVar6 = (undefined8 *)(*(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8));
  if (*(int *)(((unsigned char *)self) + 0x198) == 0) {
    plVar4 = (long *)cocos2d_Sprite_create();
    *puVar6 = (undefined8)(plVar4);
    cocos2d_Size_Size((Size *)((lift_string *)frame_80),100.0,100.0);
    lift_icall((void *)(*plVar4 + 0x150), plVar4,((lift_string *)frame_80));
    cocos2d_Color3B_Color3B((Color3B *)((lift_string *)frame_80),0xf7,0xee,0xe3);
    lift_icall((void *)(*plVar4 + 0x4b0), plVar4,((lift_string *)frame_80));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),plVar4,1);
    *(undefined1 *)(puVar6 + 3) = 0;
    lift_icall((void *)(*plVar4 + 0x160), plVar4,0);
  }
  else {
    this_01 = (Director *)cocos2d_Director_getInstance();
    this_02 = (TextureCache *)cocos2d_Director_getTextureCache(this_01);
    lift_string_lift_string(((lift_string *)frame_80),"winData/msgframe_bg2.png");
                    /* try { // try from 004b91cc to 004b91d7 has its CatchHandler @ 004b94bc */
    pTVar3 = (Texture2D *)cocos2d_TextureCache_addImage(this_02,(void *)((lift_string *)frame_80));
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uStack_88 = (decltype(uStack_88))lift_load(&_UNK_009e8a90, 0, 8);
    local_90 = (decltype(local_90))lift_load(&_DAT_009e8a88, 0, 8);
    cocos2d_Rect_Rect((Rect *)((lift_string *)frame_80),0.0,0.0,100.0,100.0);
                    /* try { // try from 004b9218 to 004b9227 has its CatchHandler @ 004b94b8 */
    plVar4 = (long *)cocos2d_Sprite_createWithTexture(pTVar3,((lift_string *)frame_80),false);
    *puVar6 = (undefined8)(plVar4);
    pTVar3 = (Texture2D *)lift_icall((void *)(*plVar4 + 0x538), (void *)plVar4);
    cocos2d_Texture2D_setTexParameters(pTVar3,(_TexParams *)&local_90);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),*puVar6,1);
    *(undefined1 *)(puVar6 + 3) = 0;
    lift_icall((void *)(*(long *)*puVar6 + 0x160), (long *)*puVar6,0);
    lift_string_lift_string(((lift_string *)frame_80),"winData/msgframe_grad.png");
                    /* try { // try from 004b9280 to 004b9287 has its CatchHandler @ 004b94b4 */
    uVar8 = (decltype(uVar8))cocos2d_Sprite_create((void *)((lift_string *)frame_80));
    puVar6[1] = (undefined8)(uVar8);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),puVar6[1],2);
  }
  *(undefined1 *)(puVar5 + 3) = 0;
  lift_icall((void *)(*(long *)*puVar5 + 0x160), (long *)*puVar5,0);
  *(undefined1 *)(puVar5 + 7) = 0;
  lift_icall((void *)(*(long *)puVar5[4] + 0x160), (long *)puVar5[4],0);
  *(undefined1 *)(puVar5 + 0xb) = 0;
  lift_icall((void *)(*(long *)puVar5[8] + 0x160), (long *)puVar5[8],0);
  *(undefined1 *)(puVar5 + 0xf) = 0;
  lift_icall((void *)(*(long *)puVar5[0xc] + 0x160), (long *)puVar5[0xc],0);
  *(undefined1 *)(puVar5 + 0x13) = 0;
  lift_icall((void *)(*(long *)puVar5[0x10] + 0x160), (long *)puVar5[0x10],0);
  *(undefined1 *)(puVar5 + 0x17) = 0;
  lift_icall((void *)(*(long *)puVar5[0x14] + 0x160), (long *)puVar5[0x14],0);
  *(undefined1 *)(puVar5 + 0x1b) = 0;
  lift_icall((void *)(*(long *)puVar5[0x18] + 0x160), (long *)puVar5[0x18],0);
  *(undefined1 *)(puVar5 + 0x1f) = 0;
  lift_icall((void *)(*(long *)puVar5[0x1c] + 0x160), (long *)puVar5[0x1c],0);
  this_03 = (ScissorNode *)(lift_new(0x380));
                    /* try { // try from 004b9410 to 004b9413 has its CatchHandler @ 004b94c0 */
  ScissorNode_ScissorNode(this_03);
  *(ScissorNode **)(*(long *)(((unsigned char *)self) + 8) + 0x10) = this_03;
  ScissorNode_setTargetOffsetNode(*(ScissorNode **)(*(long *)(((unsigned char *)self) + 8) + 0x10),param_1);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x200), *(long **)(((unsigned char *)self) + 0x18),*(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x10),4);
  *(float *)(((unsigned char *)self) + 0x20) = param_2;
  *(float *)(((unsigned char *)self) + 0x24) = 719.0 - param_3;
  fVar7 = 2.0;
  if (1.0 <= param_5) {
    fVar7 = param_5;
  }
  *(undefined4 *)self = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x38) = 0x3f800000;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = 0x3f800000;
  *(float *)(((unsigned char *)self) + 0x30) = param_4;
  *(float *)(((unsigned char *)self) + 0x34) = fVar7;
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_CommonDialogWindowBase(0x3b8db4UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, Node *, float, float, float, float, uint, int)>(&CommonDialogWindowBase_CommonDialogWindowBase));
