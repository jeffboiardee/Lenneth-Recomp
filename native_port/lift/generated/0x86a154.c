#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long initWithByteArrays(...);
// createWithByteArrays @ 0x86a154

/* cocos2d_GLProgram_createWithByteArrays(char const*, char const*,
   lift_string
   const&) */

GLProgram *
cocos2d_GLProgram_createWithByteArrays(char *param_1,char *param_2,void *param_3)

{
  GLProgram *self;
  ulong uVar1;
  
  self = (GLProgram *)(lift_new(0xd8));
  if (self != (GLProgram *)0x0) {
                    /* try { // try from 0086a188 to 0086a18f has its CatchHandler @ 0086a1ec */
    GLProgram(self);
    uVar1 = (decltype(uVar1))initWithByteArrays(self,param_1,param_2,param_3);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (GLProgram *)0x0;
    }
    else {
      link(self);
      updateUniforms(self);
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_createWithByteArrays(0x76a154UL, (void *)static_cast<GLProgram * (*)(char *, char *, void *)>(&cocos2d_GLProgram_createWithByteArrays));
