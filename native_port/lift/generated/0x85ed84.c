#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayFree @ 0x85ed84

/* cocos2d_ccArrayFree(cocos2d::_ccArray*&) */

void cocos2d_ccArrayFree(_ccArray **param_1)

{
  long lVar1;
  _ccArray *p_Var2;
  
  p_Var2 = (_ccArray *)(*param_1);
  if (p_Var2 != (_ccArray *)0x0) {
    lVar1 = *(long *)p_Var2;
    if (0 < lVar1) {
      do {
        *(long *)p_Var2 = lVar1 + -1;
        cocos2d_Ref_release(*(Ref **)(*(long *)(((unsigned char *)p_Var2) + 0x10) + (lVar1 + -1) * 8));
        lVar1 = *(long *)p_Var2;
      } while (0 < lVar1);
      p_Var2 = (_ccArray *)(*param_1);
    }
    free(*(void **)(((unsigned char *)p_Var2) + 0x10));
    free(*param_1);
    *param_1 = (_ccArray *)0x0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_ccArrayFree(0x75ed84UL, (void *)static_cast<void (*)(_ccArray **)>(&cocos2d_ccArrayFree));
