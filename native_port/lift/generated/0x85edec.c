#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayRemoveAllObjects @ 0x85edec

/* cocos2d_ccArrayRemoveAllObjects(cocos2d::_ccArray*) */

void cocos2d_ccArrayRemoveAllObjects(_ccArray *param_1)

{
  long lVar1;
  
  lVar1 = *(long *)param_1;
  while (0 < lVar1) {
    *(long *)param_1 = lVar1 + -1;
    cocos2d_Ref_release(*(Ref **)(*(long *)(((unsigned char *)param_1) + 0x10) + (lVar1 + -1) * 8));
    lVar1 = *(long *)param_1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_ccArrayRemoveAllObjects(0x75edecUL, (void *)static_cast<void (*)(_ccArray *)>(&cocos2d_ccArrayRemoveAllObjects));
