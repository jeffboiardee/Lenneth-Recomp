#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChildByTag @ 0x7ff858

/* cocos2d_Node_getChildByTag(int) const */

long __thiscall cocos2d_Node_getChildByTag(Node *self,int param_1)

{
  long *plVar1;
  long lVar2;
  
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x160));
  while( true ) {
    if (plVar1 == *(long **)(((unsigned char *)self) + 0x168)) {
      return 0;
    }
    lVar2 = *plVar1;
    if ((lVar2 != 0) && (*(int *)(lVar2 + 0x188) == param_1)) break;
    plVar1 = (long *)(plVar1 + 1);
  }
  return lVar2;
}


static lift_fn_register lift_reg_cocos2d_Node_getChildByTag(0x6ff858UL, (void *)static_cast<long (*)(Node *, int)>(&cocos2d_Node_getChildByTag));
