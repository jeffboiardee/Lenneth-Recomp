#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x40ad4c

/* ss_SSRenderTexture_draw(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

void __thiscall
ss_SSRenderTexture_draw(SSRenderTexture *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  unsigned char RVar1;
  undefined *puVar2;
  Ref *this_00;
  
  if ((Ref *)lift_load(&DAT_00c23548, 0, 8) == (Ref *)0x0) {
    this_00 = (Ref *)(lift_new(0x30));
                    /* try { // try from 0040adb4 to 0040adb7 has its CatchHandler @ 0040ae08 */
    cocos2d_Ref_Ref(this_00);
    puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
    *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
    *(undefined4 *)(((unsigned char *)this_00) + 0x28) = 0;
    *(undefined **)this_00 = puVar2 + 0x10;
    *(undefined2 *)(((unsigned char *)this_00) + 0x2c) = 1;
    cocos2d_Ref_autorelease(this_00);
    *(uint64_t *)&DAT_00c23548 = (uint64_t)this_00;
    cocos2d_Ref_retain(this_00);
    RVar1 = ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2d];
  }
  else {
    RVar1 = ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2d];
  }
  if (RVar1 == (unsigned char)0x0) {
    ((unsigned char *)lift_load(&DAT_00c23548, 0, 8))[0x2c] = (unsigned char)0x1;
  }
  cocos2d_RenderTexture_draw((RenderTexture *)self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_ss_SSRenderTexture_draw(0x30ad4cUL, (void *)static_cast<void (*)(SSRenderTexture *, Renderer *, Mat4 *, uint)>(&ss_SSRenderTexture_draw));
