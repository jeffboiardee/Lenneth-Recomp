#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DeleteInstance @ 0x4272c4

/* CMenuManager_DeleteInstance() */

extern "C" void CMenuManager_DeleteInstance(void)

{
  undefined *puVar1;
  long *plVar2;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  plVar2 = (long *)(*(long **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
  if (plVar2 != (long *)0x0) {
    if ((long *)*plVar2 != (long *)0x0) {
      lift_icall((void *)(*(long *)*plVar2 + 8), *plVar2);
    }
    *plVar2 = 0;
    if ((long *)plVar2[1] != (long *)0x0) {
      lift_icall((void *)(*(long *)plVar2[1] + 8), plVar2[1]);
    }
    plVar2[1] = 0;
    if ((long *)plVar2[2] != (long *)0x0) {
      lift_icall((void *)(*(long *)plVar2[2] + 8), plVar2[2]);
    }
    plVar2[2] = 0;
    if ((long *)plVar2[3] != (long *)0x0) {
      lift_icall((void *)(*(long *)plVar2[3] + 8), plVar2[3]);
    }
    lift_delete(plVar2);
    *(undefined8 *)puVar1 = 0;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_DeleteInstance(0x3272c4UL, (void *)static_cast<void (*)()>(&CMenuManager_DeleteInstance));
