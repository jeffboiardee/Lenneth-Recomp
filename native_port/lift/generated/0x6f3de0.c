#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long eglGetProcAddress(const char *);
// create @ 0x6f3de0

/* lift_c_cocos2d_GLViewImpl_create(lift_string const&) */

GLView * cocos2d_GLViewImpl_create(void *param_1) LIFT_C_LABEL("cocos2d_GLViewImpl_create");
/* lift_c_cocos2d_GLViewImpl_create(lift_string const&) */

GLView * cocos2d_GLViewImpl_create(void *param_1)

{
  GLView *self;
  undefined8 uVar1;
  
  self = (GLView *)(lift_new(0x60));
  cocos2d_GLView_GLView(self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4ea8) + 0x10;
  uVar1 = (decltype(uVar1))eglGetProcAddress("glGenVertexArraysOES");
  *(undefined8 *)lift_load(&PTR_glGenVertexArraysOESEXT_00bc3f78, 0, 8) = uVar1;
  uVar1 = (decltype(uVar1))eglGetProcAddress("glBindVertexArrayOES");
  *(undefined8 *)lift_load(&PTR_glBindVertexArrayOESEXT_00bc30f0, 0, 8) = uVar1;
  uVar1 = (decltype(uVar1))eglGetProcAddress("glDeleteVertexArraysOES");
  *(undefined8 *)lift_load(&PTR_glDeleteVertexArraysOESEXT_00bc3d50, 0, 8) = uVar1;
  cocos2d_Ref_autorelease((Ref *)self);
  return self;
}

static lift_fn_register lift_reg_cocos2d_GLViewImpl_create_5f3de0(0x5f3de0UL, (void *)static_cast<GLView * (*)(void *)>(&cocos2d_GLViewImpl_create));
