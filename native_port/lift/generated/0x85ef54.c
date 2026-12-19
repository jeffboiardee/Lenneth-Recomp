#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayContainsObject @ 0x85ef54

/* cocos2d_ccArrayContainsObject(cocos2d::_ccArray*, cocos2d::Ref*) */

bool cocos2d_ccArrayContainsObject(_ccArray *param_1,Ref *param_2)

{
  long lVar1;
  long lVar2;
  
  if (0 < *(long *)param_1) {
    lVar1 = 0;
    do {
      if (*(Ref **)(*(long *)(((unsigned char *)param_1) + 0x10) + lVar1 * 8) == param_2) {
        lVar2 = *(long *)lift_load(&PTR_CC_INVALID_INDEX_00bc24b8, 0, 8);
        goto LAB_0085efa0;
      }
      lVar1 = lVar1 + 1;
    } while (*(long *)param_1 != lVar1);
  }
  lVar1 = *(long *)lift_load(&PTR_CC_INVALID_INDEX_00bc24b8, 0, 8);
  lVar2 = lVar1;
LAB_0085efa0:
  return lVar1 != lVar2;
}


static lift_fn_register lift_reg_cocos2d_ccArrayContainsObject(0x75ef54UL, (void *)static_cast<bool (*)(_ccArray *, Ref *)>(&cocos2d_ccArrayContainsObject));
