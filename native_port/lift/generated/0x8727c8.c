#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getOrCreateWithGLProgramName @ 0x8727c8

/* cocos2d_GLProgramState_getOrCreateWithGLProgramName(lift_string const&, cocos2d::Texture2D*) */

undefined8
cocos2d_GLProgramState_getOrCreateWithGLProgramName__0x8727c8(void *param_1,Texture2D *param_2)

{
  size_t __n;
  alignas(8) unsigned char bVar1[0x18];
  long lVar2;
  int iVar3;
  size_t sVar4;
  GLProgramCache *pGVar5;
  GLProgram *pGVar6;
  GLProgramStateCache *pGVar7;
  undefined8 uVar8;
  void *pbVar9;
  char *pcVar10;
    alignas(8) unsigned char frame_60[0x18];
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  if ((param_2 == (Texture2D *)0x0) || (iVar3 = cocos2d_Texture2D_getAlphaTextureName(param_2), iVar3 == 0)
     ) {
LAB_008728e0:
    pGVar5 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
    pGVar6 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(pGVar5,param_1);
    uVar8 = 0;
    if (pGVar6 != (GLProgram *)0x0) {
      pGVar7 = (GLProgramStateCache *)cocos2d_GLProgramStateCache_getInstance();
      uVar8 = (decltype(uVar8))cocos2d_GLProgramStateCache_getGLProgramState(pGVar7,pGVar6);
      if (*(long *)(lVar2 + 0x28) == local_48) {
        return uVar8;
      }
      goto LAB_008729f8;
    }
  }
  else {
    pcVar10 = (char *)(*(char **)lift_load(&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_00bc4bb8, 0, 8));
    sVar4 = strlen(pcVar10);
    lift_store(&bVar1, (uint64_t)(*(uint64_t *)param_1));
    __n = (ulong)((byte)lift_load(&bVar1, 0, 1) >> 1);
    if (((byte)lift_load(&bVar1, 0, 1) & 1) != 0) {
      __n = *(size_t *)((char *)param_1 + 8);
    }
    if (sVar4 == __n) {
      if (sVar4 != 0) {
        if (sVar4 == 0xffffffffffffffff) {
                    /* try { // try from 008729fc to 00872a03 has its CatchHandler @ 00872a1c */
          FUN_003ea158("basic_string");
LAB_00872a04:
                    /* try { // try from 00872a04 to 00872a0b has its CatchHandler @ 00872a18 */
          FUN_003ea158("basic_string");
          goto LAB_00872a0c;
        }
        pbVar9 = (void *)(*(void **)((char *)param_1 + 0x10));
        if (((byte)lift_load(&bVar1, 0, 1) & 1) == 0) {
          pbVar9 = (void *)((char *)param_1 + 1);
        }
        iVar3 = memcmp(pbVar9,pcVar10,sVar4);
        if (iVar3 != 0) goto LAB_00872858;
      }
      lift_string_lift_string
                (((lift_string *)frame_60),*(char **)lift_load(&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_00bc4320, 0, 8));
                    /* try { // try from 00872928 to 00872947 has its CatchHandler @ 00872a28 */
      pGVar5 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
      pGVar6 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(pGVar5,(void *)((lift_string *)frame_60));
      uVar8 = 0;
      if (pGVar6 != (GLProgram *)0x0) {
        pGVar7 = (GLProgramStateCache *)cocos2d_GLProgramStateCache_getInstance();
        uVar8 = (decltype(uVar8))cocos2d_GLProgramStateCache_getGLProgramState(pGVar7,pGVar6);
      }
    }
    else {
LAB_00872858:
      pcVar10 = (char *)(*(char **)lift_load(&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP_00bc1d38, 0, 8));
      sVar4 = strlen(pcVar10);
      if (sVar4 == __n) {
        if (__n != 0) {
          if (__n == 0xffffffffffffffff) goto LAB_00872a04;
          pbVar9 = (void *)(*(void **)((char *)param_1 + 0x10));
          if (((byte)lift_load(&bVar1, 0, 1) & 1) == 0) {
            pbVar9 = (void *)((char *)param_1 + 1);
          }
          iVar3 = memcmp(pbVar9,pcVar10,__n);
          if (iVar3 != 0) goto LAB_0087289c;
        }
        lift_string_lift_string
                  (((lift_string *)frame_60),*(char **)lift_load(&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_NO_MVP_00bc4cd0, 0, 8))
        ;
                    /* try { // try from 00872960 to 0087297f has its CatchHandler @ 00872a24 */
        pGVar5 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
        pGVar6 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(pGVar5,(void *)((lift_string *)frame_60));
        uVar8 = 0;
        if (pGVar6 != (GLProgram *)0x0) {
          pGVar7 = (GLProgramStateCache *)cocos2d_GLProgramStateCache_getInstance();
          uVar8 = (decltype(uVar8))cocos2d_GLProgramStateCache_getGLProgramState(pGVar7,pGVar6);
        }
      }
      else {
LAB_0087289c:
        pcVar10 = (char *)(*(char **)lift_load(&PTR_SHADER_NAME_POSITION_GRAYSCALE_00bc4e58, 0, 8));
        sVar4 = strlen(pcVar10);
        if (sVar4 != __n) goto LAB_008728e0;
        if (__n != 0) {
          if (__n == 0xffffffffffffffff) {
LAB_00872a0c:
                    /* try { // try from 00872a0c to 00872a13 has its CatchHandler @ 00872a14 */
            FUN_003ea158("basic_string");
                    /* WARNING: Subroutine does not return */
                    /* catch(type#1 @ 00000000) { ... } // from try @ 00872a0c with catch @ 00872a14
                        */
            lift_unreachable();
          }
          pbVar9 = (void *)(*(void **)((char *)param_1 + 0x10));
          if (((byte)lift_load(&bVar1, 0, 1) & 1) == 0) {
            pbVar9 = (void *)((char *)param_1 + 1);
          }
          iVar3 = memcmp(pbVar9,pcVar10,__n);
          if (iVar3 != 0) goto LAB_008728e0;
        }
        lift_string_lift_string
                  (((lift_string *)frame_60),*(char **)lift_load(&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_GRAY_NO_MVP_00bc2618, 0, 8));
                    /* try { // try from 00872998 to 008729b7 has its CatchHandler @ 00872a20 */
        pGVar5 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
        pGVar6 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(pGVar5,(void *)((lift_string *)frame_60));
        uVar8 = 0;
        if (pGVar6 != (GLProgram *)0x0) {
          pGVar7 = (GLProgramStateCache *)cocos2d_GLProgramStateCache_getInstance();
          uVar8 = (decltype(uVar8))cocos2d_GLProgramStateCache_getGLProgramState(pGVar7,pGVar6);
        }
      }
    }
    if (((byte)((unsigned char *)frame_60)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_60 + 0x10))));
    }
  }
  if (*(long *)(lVar2 + 0x28) == local_48) {
    return uVar8;
  }
LAB_008729f8:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_getOrCreateWithGLProgramName(0x7727c8UL, (void *)static_cast<undefined8 (*)(void *, Texture2D *)>(&cocos2d_GLProgramState_getOrCreateWithGLProgramName__0x8727c8));
