#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x409cbc

/* ss_SSRenderTexture_create(int, int) */

RenderTexture * ss_SSRenderTexture_create(int param_1,int param_2)

{
  RenderTexture *self;
  ulong uVar1;
  
  self = (RenderTexture *)(lift_new(0x680));
  if (self != (RenderTexture *)0x0) {
    memset(self,0,0x680);
                    /* try { // try from 00409cfc to 00409d03 has its CatchHandler @ 00409d64 */
    cocos2d_RenderTexture_RenderTexture(self);
    *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4920) + 0x10;
    uVar1 = (decltype(uVar1))cocos2d_RenderTexture_initWithWidthAndHeight(self,param_1,param_2,2,0);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (RenderTexture *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_ss_SSRenderTexture_create(0x309cbcUL, (void *)static_cast<RenderTexture * (*)(int, int)>(&ss_SSRenderTexture_create));
