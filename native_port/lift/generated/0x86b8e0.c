#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindAttribLocation @ 0x86b8e0

/* cocos2d_GLProgram_bindAttribLocation(lift_string const&, unsigned int) const */

void __thiscall
cocos2d_GLProgram_bindAttribLocation(GLProgram *self,void *param_1,uint param_2)

{
  void *pbVar1;
  
  pbVar1 = (void *)(*(void **)((char *)param_1 + 0x10));
  if (((byte)*(byte *)param_1 & 1) == 0) {
    pbVar1 = (void *)((char *)param_1 + 1);
  }
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),param_2,pbVar1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_bindAttribLocation(0x76b8e0UL, (void *)static_cast<void (*)(GLProgram *, void *, uint)>(&cocos2d_GLProgram_bindAttribLocation));
