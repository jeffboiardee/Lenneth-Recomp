#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getClipNode @ 0x4ae87c

/* WindowManager_WINDOW_DATA_getClipNode() */

void __thiscall WindowManager_WINDOW_DATA_getClipNode(WINDOW_DATA *self)

{
  ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xe8));
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_getClipNode(0x3ae87cUL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_getClipNode));
