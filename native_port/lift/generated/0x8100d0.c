#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long ccNextPOT(...);
// initWithWidthAndHeight @ 0x8100d0

/* cocos2d_RenderTexture_initWithWidthAndHeight(int, int, cocos2d::Texture2D::PixelFormat,
   unsigned int) */

undefined8 __thiscall
cocos2d_RenderTexture_initWithWidthAndHeight__0x8100d0(RenderTexture *self,int param_1,int param_2,undefined4 param_4,int param_5)

{
  RenderTexture *pRVar1;
  long lVar2;
  undefined4 uVar3;
  Rect *pRVar4;
  long lVar5;
  Configuration *pCVar6;
  ulong uVar7;
  void *__s;
  Texture2D *pTVar8;
  Ref *this_00;
  undefined8 uVar9;
  int iVar10;
  int iVar11;
  size_t __size;
  float fVar12;
  float fVar13;
  alignas(8) unsigned char local_98[0x10];
  void *local_88;
  undefined4 local_7c;
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  cocos2d_Rect_Rect((Rect *)local_98,0.0,0.0,(float)param_1,(float)param_2);
                    /* try { // try from 00810130 to 00810143 has its CatchHandler @ 0081054c */
  pRVar4 = (Rect *)cocos2d_Rect_assign((Rect *)(((unsigned char *)self) + 0x2c4),(Rect *)local_98);
  cocos2d_Rect_assign((Rect *)(((unsigned char *)self) + 0x2d4),pRVar4);
  lVar5 = (decltype(lVar5))cocos2d_Director_getInstance();
  iVar10 = (int)(*(float *)(lVar5 + 0x188) * (float)param_1);
  lVar5 = (decltype(lVar5))cocos2d_Director_getInstance();
  iVar11 = (int)(*(float *)(lVar5 + 0x188) * (float)param_2);
  fVar12 = (float)iVar10;
  fVar13 = (float)iVar11;
  cocos2d_Rect_Rect((Rect *)local_98,0.0,0.0,fVar12,fVar13);
                    /* try { // try from 00810188 to 0081018f has its CatchHandler @ 00810548 */
  cocos2d_Rect_assign((Rect *)(((unsigned char *)self) + 0x2e4),(Rect *)local_98);
  glGetIntegerv(0x8ca6,((unsigned char *)self) + 0x300);
  pCVar6 = (Configuration *)cocos2d_Configuration_getInstance();
  uVar7 = (decltype(uVar7))cocos2d_Configuration_supportsNPOT(pCVar6);
  if ((uVar7 & 1) == 0) {
    iVar10 = ccNextPOT(iVar10);
    iVar11 = ccNextPOT(iVar11);
  }
  __size = (size_t)(iVar10 * iVar11 * 4);
  __s = malloc(__size);
  if (__s == (void *)0x0) {
    uVar9 = 0;
    goto LAB_008104c4;
  }
  memset(__s,0,__size);
  *(undefined4 *)(((unsigned char *)self) + 800) = param_4;
  pTVar8 = (Texture2D *)(lift_new(0x70));
  if (pTVar8 == (Texture2D *)0x0) {
    uVar9 = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x308) = 0;
  }
  else {
                    /* try { // try from 00810204 to 00810207 has its CatchHandler @ 0081052c */
    cocos2d_Texture2D_Texture2D(pTVar8);
    uVar3 = *(undefined4 *)(((unsigned char *)self) + 800);
    *(Texture2D **)(((unsigned char *)self) + 0x308) = pTVar8;
    cocos2d_Size_Size((Size *)local_98,fVar12,fVar13);
    cocos2d_Texture2D_initWithData(pTVar8,__s,__size,uVar3,iVar10,iVar11,(Rect *)local_98);
    glGetIntegerv(0x8ca7,&local_7c);
    pCVar6 = (Configuration *)cocos2d_Configuration_getInstance();
    lift_string_lift_string
              ((lift_string *)
               local_98,"GL_QCOM");
                    /* try { // try from 00810264 to 0081026f has its CatchHandler @ 00810510 */
    uVar7 = (decltype(uVar7))cocos2d_Configuration_checkForGLExtension(pCVar6,(void *)local_98);
    if (((byte)(uintptr_t)local_98[0] & 1) != 0) {
      lift_delete(local_88);
    }
    if ((uVar7 & 1) != 0) {
      pTVar8 = (Texture2D *)(lift_new(0x70));
      if (pTVar8 == (Texture2D *)0x0) {
        uVar9 = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x310) = 0;
        goto LAB_008104bc;
      }
                    /* try { // try from 008102a0 to 008102a3 has its CatchHandler @ 0081050c */
      cocos2d_Texture2D_Texture2D(pTVar8);
      uVar3 = *(undefined4 *)(((unsigned char *)self) + 800);
      *(Texture2D **)(((unsigned char *)self) + 0x310) = pTVar8;
      cocos2d_Size_Size((Size *)local_98,fVar12,fVar13);
      cocos2d_Texture2D_initWithData(pTVar8,__s,__size,uVar3,iVar10,iVar11,(Rect *)local_98);
    }
    glGenFramebuffers(1,((unsigned char *)self) + 0x2f4);
    glBindFramebuffer(0x8d40,*(undefined4 *)(((unsigned char *)self) + 0x2f4));
    uVar3 = (decltype(uVar3))cocos2d_Texture2D_getName(*(Texture2D **)(((unsigned char *)self) + 0x308));
    glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar3,0);
    if (param_5 != 0) {
      pCVar6 = (Configuration *)cocos2d_Configuration_getInstance();
      uVar7 = (decltype(uVar7))cocos2d_Configuration_supportsOESPackedDepthStencil(pCVar6);
      pRVar1 = (RenderTexture *)(((unsigned char *)self) + 0x2f8);
      glGenRenderbuffers(1,pRVar1);
      if ((uVar7 & 1) == 0) {
        glGenRenderbuffers(1,((unsigned char *)self) + 0x2fc);
        glBindRenderbuffer(0x8d41,*(undefined4 *)(((unsigned char *)self) + 0x2f8));
        pCVar6 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar7 = (decltype(uVar7))cocos2d_Configuration_supportsOESDepth24(pCVar6);
        uVar3 = 0x81a5;
        if ((uVar7 & 1) != 0) {
          uVar3 = 0x81a6;
        }
        glRenderbufferStorage(0x8d41,uVar3,iVar10,iVar11);
        glBindRenderbuffer(0x8d41,*(undefined4 *)(((unsigned char *)self) + 0x2fc));
        glRenderbufferStorage(0x8d41,0x8d48,iVar10,iVar11);
        glFramebufferRenderbuffer(0x8d40,0x8d00,0x8d41,*(undefined4 *)(((unsigned char *)self) + 0x2f8));
        uVar3 = *(undefined4 *)(((unsigned char *)self) + 0x2fc);
      }
      else {
        glBindRenderbuffer(0x8d41,*(undefined4 *)pRVar1);
        glRenderbufferStorage(0x8d41,param_5,iVar10,iVar11);
        glFramebufferRenderbuffer(0x8d40,0x8d00,0x8d41,*(undefined4 *)pRVar1);
        if (param_5 != 0x88f0) goto LAB_00810418;
        uVar3 = *(undefined4 *)pRVar1;
      }
      glFramebufferRenderbuffer(0x8d40,0x8d20,0x8d41,uVar3);
    }
LAB_00810418:
    cocos2d_Texture2D_setAliasTexParameters(*(Texture2D **)(((unsigned char *)self) + 0x308));
    this_00 = (Ref *)cocos2d_Sprite_createWithTexture(*(Texture2D **)(((unsigned char *)self) + 0x308));
    if (this_00 != (Ref *)0x0) {
      cocos2d_Ref_retain(this_00);
    }
    if (*(Ref **)(((unsigned char *)self) + 0x348) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x348));
    }
    *(Ref **)(((unsigned char *)self) + 0x348) = this_00;
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x308));
    uVar9 = 1;
    cocos2d_Sprite_setFlippedY(*(Sprite **)(((unsigned char *)self) + 0x348),true);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x348) + 0x5a8), *(long **)(((unsigned char *)self) + 0x348),lift_load(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0, 0, 8));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x348) + 0x4d0), *(long **)(((unsigned char *)self) + 0x348),1);
    glBindRenderbuffer(0x8d41,local_7c);
    glBindFramebuffer(0x8d40,*(undefined4 *)(((unsigned char *)self) + 0x300));
    *(unsigned char *)((char *)((unsigned char *)self) + 0x340) = 0x0;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,*(undefined8 *)(((unsigned char *)self) + 0x348));
  }
LAB_008104bc:
  free(__s);
LAB_008104c4:
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}


static lift_fn_register lift_reg_cocos2d_RenderTexture_initWithWidthAndHeight(0x7100d0UL, (void *)static_cast<undefined8 (*)(RenderTexture *, int, int, undefined4, int)>(&cocos2d_RenderTexture_initWithWidthAndHeight__0x8100d0));
