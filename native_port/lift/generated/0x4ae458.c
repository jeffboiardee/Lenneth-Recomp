#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~WINDOW_DATA @ 0x4ae458

/* WindowManager_WINDOW_DATA_dtor() */

void __thiscall WindowManager_WINDOW_DATA_dtor(WINDOW_DATA *self)

{
  void *pvVar1;
  
                    /* try { // try from 004ae46c to 004ae46f has its CatchHandler @ 004ae494 */
  WindowManager_ButtonDataMgr_clear((ButtonDataMgr *)(((unsigned char *)self) + 0x108));
  pvVar1 = *(void **)(((unsigned char *)self) + 0x110);
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x118) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_dtor(0x3ae458UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_dtor));
