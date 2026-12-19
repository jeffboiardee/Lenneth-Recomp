#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~WindowManager @ 0x4af5e0

/* WindowManager_dtor() */

void __thiscall WindowManager_dtor(WindowManager *self)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  
  pvVar3 = *(void **)self;
  if (pvVar3 == (void *)0x0) {
    return;
  }
  pvVar2 = *(void **)(((unsigned char *)self) + 8);
  if (*(void **)(((unsigned char *)self) + 8) == pvVar3) {
    pvVar2 = pvVar3;
  }
  else {
    do {
                    /* try { // try from 004af620 to 004af623 has its CatchHandler @ 004af664 */
      ButtonDataMgr_clear((ButtonDataMgr *)((long)pvVar2 + -0x38));
      pvVar1 = *(void **)((long)pvVar2 + -0x30);
      pvVar4 = (void *)((long)pvVar2 + -0x140);
      if (pvVar1 != (void *)0x0) {
        *(void **)((long)pvVar2 + -0x28) = pvVar1;
        lift_delete(pvVar1);
      }
      pvVar2 = pvVar4;
    } while (pvVar3 != pvVar4);
    pvVar2 = *(void **)self;
  }
  *(void **)(((unsigned char *)self) + 8) = pvVar3;
  lift_delete(pvVar2);
  return;
}


static lift_fn_register lift_reg_WindowManager_dtor(0x3af5e0UL, (void *)static_cast<void (*)(WindowManager *)>(&WindowManager_dtor));
