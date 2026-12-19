#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTexture @ 0x8bc628

/* cocos2d_AtlasNode_initWithTexture(cocos2d::Texture2D*, int, int, int) */

unsigned long __thiscall
cocos2d_AtlasNode_initWithTexture(AtlasNode *self,Texture2D *param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  unsigned char AVar2;
  undefined2 uVar3;
  long lVar4;
  undefined *puVar5;
  byte bVar6;
  TextureAtlas *this_00;
  Texture2D *pTVar7;
  ulong uVar8;
  undefined8 uVar9;
    alignas(8) unsigned char frame_70[0x18];
  long local_58;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_WHITE_00bc3bb8, 0, 8);
  lVar4 = tpidr_el0;
  local_58 = *(long *)(lVar4 + 0x28);
  *(int *)(((unsigned char *)self) + 0x2d0) = param_2;
  *(int *)(((unsigned char *)self) + 0x2d4) = param_3;
  AVar2 = *(unsigned char *)(puVar5 + 2);
  uVar3 = *(undefined2 *)puVar5;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e8) = 0x1;
  ((unsigned char *)self)[0x2da] = AVar2;
  *(undefined2 *)(((unsigned char *)self) + 0x2d8) = uVar3;
  puVar5 = (decltype(puVar5))lift_load(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x2ec) = *(undefined8 *)lift_load(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0, 0, 8);
  this_00 = (TextureAtlas *)(lift_new(0x50));
  if (this_00 != (TextureAtlas *)0x0) {
                    /* try { // try from 008bc6b0 to 008bc6b7 has its CatchHandler @ 008bc7b0 */
    cocos2d_TextureAtlas_TextureAtlas(this_00);
  }
  *(TextureAtlas **)(((unsigned char *)self) + 0x2e0) = this_00;
  cocos2d_TextureAtlas_initWithTexture(this_00,param_1,(long)param_4);
  uVar9 = 0;
  if (*(TextureAtlas **)(((unsigned char *)self) + 0x2e0) != (TextureAtlas *)0x0) {
    pTVar7 = (Texture2D *)cocos2d_TextureAtlas_getTexture(*(TextureAtlas **)(((unsigned char *)self) + 0x2e0));
    uVar8 = (decltype(uVar8))cocos2d_Texture2D_hasPremultipliedAlpha(pTVar7);
    bVar1 = (uVar8 & 1) == 0;
    if (bVar1) {
      uVar9 = *(undefined8 *)lift_load(&PTR_ALPHA_NON_PREMULTIPLIED_00bc3fd0, 0, 8);
    }
    else {
      uVar9 = *(undefined8 *)puVar5;
    }
    *(undefined8 *)(((unsigned char *)self) + 0x2ec) = uVar9;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4d0), self,!bVar1);
    pTVar7 = (Texture2D *)cocos2d_TextureAtlas_getTexture(*(TextureAtlas **)(((unsigned char *)self) + 0x2e0));
    bVar6 = cocos2d_Texture2D_hasPremultipliedAlpha(pTVar7);
    ((unsigned char *)self)[0x2e8] = (unsigned char)(bVar6 & 1);
    cocos2d_AtlasNode_calculateMaxItems(self);
    *(long *)(((unsigned char *)self) + 0x2f8) = (long)param_4;
    lift_string_lift_string
              (((lift_string *)frame_70),*(char **)lift_load(&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP_00bc1d38, 0, 8));
                    /* try { // try from 008bc74c to 008bc76b has its CatchHandler @ 008bc7cc */
    uVar9 = (decltype(uVar9))cocos2d_GLProgramState_getOrCreateWithGLProgramName((void *)((lift_string *)frame_70),param_1);
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x300), self,uVar9);
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
    uVar9 = 1;
  }
  if (*(long *)(lVar4 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}


static lift_fn_register lift_reg_cocos2d_AtlasNode_initWithTexture(0x7bc628UL, (void *)static_cast<unsigned long (*)(AtlasNode *, Texture2D *, int, int, int)>(&cocos2d_AtlasNode_initWithTexture));
