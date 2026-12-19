#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ensureCapacityGLLine @ 0x7ed2e0

/* cocos2d_DrawNode_ensureCapacityGLLine(int) */

void __thiscall cocos2d_DrawNode_ensureCapacityGLLine(DrawNode *self,int param_1)

{
  int iVar1;
  void *pvVar2;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x30c);
  if (iVar1 < *(int *)(((unsigned char *)self) + 0x310) + param_1) {
    if (param_1 <= iVar1) {
      param_1 = iVar1;
    }
    *(int *)(((unsigned char *)self) + 0x30c) = param_1 + iVar1;
    pvVar2 = realloc(*(void **)(((unsigned char *)self) + 0x318),(long)(param_1 + iVar1) * 0x14);
    *(void **)(((unsigned char *)self) + 0x318) = pvVar2;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_ensureCapacityGLLine(0x6ed2e0UL, (void *)static_cast<void (*)(DrawNode *, int)>(&cocos2d_DrawNode_ensureCapacityGLLine));
