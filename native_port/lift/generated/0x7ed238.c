#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ensureCapacity @ 0x7ed238

/* cocos2d_DrawNode_ensureCapacity(int) */

void __thiscall cocos2d_DrawNode_ensureCapacity(DrawNode *self,int param_1)

{
  int iVar1;
  void *pvVar2;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x2d8);
  if (iVar1 < *(int *)(((unsigned char *)self) + 0x2dc) + param_1) {
    if (param_1 <= iVar1) {
      param_1 = iVar1;
    }
    *(int *)(((unsigned char *)self) + 0x2d8) = param_1 + iVar1;
    pvVar2 = realloc(*(void **)(((unsigned char *)self) + 0x2e0),(long)(param_1 + iVar1) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2e0) = pvVar2;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_ensureCapacity(0x6ed238UL, (void *)static_cast<void (*)(DrawNode *, int)>(&cocos2d_DrawNode_ensureCapacity));
