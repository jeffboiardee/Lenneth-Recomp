#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~GLProgramState @ 0x87380c

/* cocos2d_GLProgramState_dtor() */

void __thiscall cocos2d_GLProgramState_dtor__0x87380c(GLProgramState *self)

{
  /* NOTE: hand-fixed: D2 (base destructor) by vaddr */
  lift_fcall(0x7735a8UL, self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_dtor__0x87380c(0x77380cUL, reinterpret_cast<void *>(&cocos2d_GLProgramState_dtor__0x87380c));
