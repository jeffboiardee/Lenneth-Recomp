#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// remove @ 0x4027b8

/* fine_lib_Lib_MultiInput_remove() */

void __thiscall fine_lib_Lib_MultiInput_remove(Lib_MultiInput *self)

{
  long lVar1;
  
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    lVar1 = (decltype(lVar1))cocos2d_Director_getInstance();
    cocos2d_EventDispatcher_removeEventListener(*(EventDispatcher **)(lVar1 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0x10));
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_remove(0x3027b8UL, (void *)static_cast<void (*)(Lib_MultiInput *)>(&fine_lib_Lib_MultiInput_remove));
