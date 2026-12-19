#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGLDefaultValues @ 0x83c660

/* lift_c_cocos2d_Director_setGLDefaultValues() */

void __thiscall cocos2d_Director_setGLDefaultValues(Director *self) LIFT_C_LABEL("cocos2d_Director_setGLDefaultValues");
/* lift_c_cocos2d_Director_setGLDefaultValues() */

void __thiscall cocos2d_Director_setGLDefaultValues(Director *self)

{
  cocos2d_GL_blendFunc(1,0x303);
  cocos2d_Renderer_setDepthTest(*(Renderer **)(((unsigned char *)self) + 0x198),false);
  cocos2d_Director_setProjection(self,*(undefined4 *)(((unsigned char *)self) + 0x17c));
  return;
}

static lift_fn_register lift_reg_cocos2d_Director_setGLDefaultValues_73c660(0x73c660UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_setGLDefaultValues));
