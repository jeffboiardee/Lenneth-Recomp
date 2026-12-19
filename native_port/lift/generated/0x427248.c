#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuManager @ 0x427248

/* CMenuManager_dtor() */

void __thiscall CMenuManager_dtor(CMenuManager *self)

{
  if (*(long **)self != (long *)0x0) {
    lift_icall((void *)(**(long **)((unsigned char *)self) + 8), *(long **)((unsigned char *)self));
  }
  *(undefined8 *)self = 0;
  if (*(long **)(((unsigned char *)self) + 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 8) + 8), *(long **)(((unsigned char *)self) + 8));
  }
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if (*(long **)(((unsigned char *)self) + 0x10) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 8), *(long **)(((unsigned char *)self) + 0x10));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  if (*(long **)(((unsigned char *)self) + 0x18) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 8), *(long **)(((unsigned char *)self) + 0x18));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuManager_dtor(0x327248UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_dtor));
