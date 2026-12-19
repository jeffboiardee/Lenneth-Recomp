#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// enableVertexAttribs @ 0x88c798

/* cocos2d_GL_enableVertexAttribs(unsigned int) */

void cocos2d_GL_enableVertexAttribs__0x88c798(uint param_1)

{
  uint uVar1;
  ulong uVar2;
  uint uVar3;
  
  cocos2d_Configuration_getInstance();
  uVar2 = (decltype(uVar2))cocos2d_Configuration_supportsShareableVAO();
  if (((*(int32_t *)&DAT_00d8a188) != 0) && ((uVar2 & 1) != 0)) {
    *(uint32_t *)&DAT_00d8a188 = (uint32_t)(0);
    lift_icall((void *)(PTR_glBindVertexArrayOESEXT_00bc30f0), 0);
  }
  uVar3 = 0;
  do {
    uVar1 = 1 << (ulong)(uVar3 & 0x1f);
    if (((uVar1 & param_1) != 0) != (((*(int32_t *)&DAT_00d8a184) & uVar1) != 0)) {
      if ((uVar1 & param_1) == 0) {
        glDisableVertexAttribArray(uVar3);
      }
      else {
        glEnableVertexAttribArray();
      }
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 != 0x10);
  *(uint32_t *)&DAT_00d8a184 = (uint32_t)(param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_enableVertexAttribs(0x78c798UL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_enableVertexAttribs__0x88c798));
