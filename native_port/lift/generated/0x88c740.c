#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindVAO @ 0x88c740

/* cocos2d_GL_bindVAO(unsigned int) */

void cocos2d_GL_bindVAO(uint param_1)

{
  ulong uVar1;
  
  cocos2d_Configuration_getInstance();
  uVar1 = (decltype(uVar1))cocos2d_Configuration_supportsShareableVAO();
  if (((*(int32_t *)&DAT_00d8a188) == param_1) || ((uVar1 & 1) == 0)) {
    return;
  }
  *(uint32_t *)&DAT_00d8a188 = (uint32_t)(param_1);
                    /* WARNING: Could not recover jumptable at 0x0088c788. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(PTR_glBindVertexArrayOESEXT_00bc30f0), param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_bindVAO(0x78c740UL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_bindVAO));
