#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x4af1b8

/* WindowManager_WINDOW_DATA_clear() */

void __thiscall WindowManager_WINDOW_DATA_clear(WINDOW_DATA *self)

{
  long *plVar1;
  long lVar2;
  
  WindowManager_ButtonDataMgr_clear((ButtonDataMgr *)(((unsigned char *)self) + 0x108));
  if (*(ScrollModule **)(((unsigned char *)self) + 0xe8) != (ScrollModule *)0x0) {
    ScrollModule_setCenter(*(ScrollModule **)(((unsigned char *)self) + 0xe8),0.0,0.0,*(int *)(((unsigned char *)self) + 0xf0),1.0,1.0,(Node *)0x0);
  }
  lVar2 = (long)*(int *)(((unsigned char *)self) + 0xf4);
  if (*(int *)(((unsigned char *)self) + 0xf4) < 3) {
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x10));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x18));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x20));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x28));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x30));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x38));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x40));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + lVar2 * 0x40 + 0x48));
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
    }
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0xd0));
  if (plVar1 != (long *)0x0) {
    lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0xd8));
  if (plVar1 != (long *)0x0) {
    lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x0;
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_clear(0x3af1b8UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_clear));
