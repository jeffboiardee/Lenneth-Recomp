#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// childrenAlloc @ 0x7ff7b4

/* cocos2d_Node_childrenAlloc() */

void __thiscall cocos2d_Node_childrenAlloc(Node *self)

{
  void *pvVar1;
  void *pvVar2;
  long lVar3;
  
  pvVar2 = *(void **)(((unsigned char *)self) + 0x160);
  if ((ulong)(*(long *)(((unsigned char *)self) + 0x170) - (long)pvVar2 >> 3) < 4) {
    lVar3 = *(long *)(((unsigned char *)self) + 0x168) - (long)pvVar2;
    pvVar1 = (decltype(pvVar1))lift_new(0x20);
    if (0 < lVar3) {
      __memcpy_chk(pvVar1,pvVar2,lVar3,0x20);
      pvVar2 = *(void **)(((unsigned char *)self) + 0x160);
    }
    *(void **)(((unsigned char *)self) + 0x160) = pvVar1;
    *(long *)(((unsigned char *)self) + 0x168) = (long)pvVar1 + lVar3;
    *(long *)(((unsigned char *)self) + 0x170) = (long)pvVar1 + 0x20;
    if (pvVar2 != (void *)0x0) {
      lift_delete(pvVar2);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_childrenAlloc(0x6ff7b4UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_childrenAlloc));
