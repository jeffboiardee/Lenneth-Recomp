#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4aeb78

/* WindowManager_WINDOW_DATA_update(bool) */

void __thiscall WindowManager_WINDOW_DATA_update(WINDOW_DATA *self,bool param_1)

{
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x74] == '\0') {
    return;
  }
  if (((unsigned char *)self)[0x100] == (unsigned char)0x0) {
    WindowManager_WINDOW_DATA_init(self);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x102) = 0x1;
  WindowManager_WINDOW_DATA_updateDrawWin(self);
  if (!param_1) {
    ScrollModule_setCenter(*(ScrollModule **)(((unsigned char *)self) + 0xe8),
               *(float *)((unsigned char *)self) + -1.0 + (*(float *)(((unsigned char *)self) + 8) + 2.0) * 0.5,
               *(float *)(((unsigned char *)self) + 4) + -1.0 + (*(float *)(((unsigned char *)self) + 0xc) + 2.0) * 0.5,
               *(int *)(((unsigned char *)self) + 0xf0),*(float *)(((unsigned char *)self) + 8) + 2.0,*(float *)(((unsigned char *)self) + 0xc) + 2.0,
               (Node *)0x0);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x102) = 0x0;
  if (((unsigned char *)self)[0x103] != (unsigned char)0x0) {
    WindowManager_WINDOW_DATA_updateAlpha(self);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x103) = 0x1;
  }
  ScrollModule_update(*(ScrollModule **)(((unsigned char *)self) + 0xe8));
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_update(0x3aeb78UL, (void *)static_cast<void (*)(WINDOW_DATA *, bool)>(&WindowManager_WINDOW_DATA_update));
