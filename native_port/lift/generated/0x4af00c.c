#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setClipArea @ 0x4af00c

/* WindowManager_WINDOW_DATA_setClipArea() */

void __thiscall WindowManager_WINDOW_DATA_setClipArea(WINDOW_DATA *self)

{
  ScrollModule_setCenter(*(ScrollModule **)(((unsigned char *)self) + 0xe8),
             *(float *)((unsigned char *)self) + -1.0 + (*(float *)(((unsigned char *)self) + 8) + 2.0) * 0.5,
             *(float *)(((unsigned char *)self) + 4) + -1.0 + (*(float *)(((unsigned char *)self) + 0xc) + 2.0) * 0.5,
             *(int *)(((unsigned char *)self) + 0xf0),*(float *)(((unsigned char *)self) + 8) + 2.0,*(float *)(((unsigned char *)self) + 0xc) + 2.0,
             (Node *)0x0);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setClipArea(0x3af00cUL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_setClipArea));
