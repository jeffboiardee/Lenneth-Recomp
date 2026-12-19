#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpenGLView @ 0x83d490

/* lift_c_cocos2d_Director_setOpenGLView(cocos2d::GLView*) */

void __thiscall cocos2d_Director_setOpenGLView__0x83d490(Director *self,GLView *param_1) LIFT_C_LABEL("cocos2d_Director_setOpenGLView__0x83d490");
/* lift_c_cocos2d_Director_setOpenGLView(cocos2d::GLView*) */

void __thiscall cocos2d_Director_setOpenGLView__0x83d490(Director *self,GLView *param_1)

{
  Configuration *this_00;
  Size *pSVar1;
  Ref *this_01;
  
  if (*(GLView **)(((unsigned char *)self) + 0xf0) == param_1) {
    return;
  }
  this_00 = (Configuration *)cocos2d_Configuration_getInstance();
  cocos2d_Configuration_gatherGPUInfo(this_00);
  if (*(Ref **)(((unsigned char *)self) + 0xf0) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0xf0));
  }
  *(GLView **)(((unsigned char *)self) + 0xf0) = param_1;
  cocos2d_Ref_retain((Ref *)param_1);
  pSVar1 = (Size *)lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xf0) + 0xb0), *(long **)(((unsigned char *)self) + 0xf0));
  lift_assign_blob((Size *)(((unsigned char *)self) + 0x180),pSVar1);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1a8) = 0x1;
  if (*(long *)(((unsigned char *)self) + 0xf0) != 0) {
    cocos2d_GL_blendFunc(1,0x303);
    cocos2d_Renderer_setDepthTest(*(Renderer **)(((unsigned char *)self) + 0x198),false);
    cocos2d_Director_setProjection(self,*(undefined4 *)(((unsigned char *)self) + 0x17c));
  }
  cocos2d_Renderer_initGLView(*(Renderer **)(((unsigned char *)self) + 0x198));
  if (*(EventDispatcher **)(((unsigned char *)self) + 0xb0) != (EventDispatcher *)0x0) {
    cocos2d_EventDispatcher_setEnabled(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),true);
  }
  this_01 = (Ref *)cocos2d_experimental_FrameBuffer_getOrCreateDefaultFBO(*(GLView **)(((unsigned char *)self) + 0xf0));
  *(Ref **)(((unsigned char *)self) + 0x1a0) = this_01;
  cocos2d_Ref_retain(this_01);
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_setOpenGLView__0x83d490(0x73d490UL, reinterpret_cast<void *>(&cocos2d_Director_setOpenGLView__0x83d490));
