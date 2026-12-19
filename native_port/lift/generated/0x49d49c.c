#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// closeFunc @ 0x49d49c

/* CMenuCampMain_closeFunc() */

void __thiscall CMenuCampMain_closeFunc(CMenuCampMain *self)

{
  if (((unsigned char *)self)[0x1b8] != (unsigned char)0x0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1c2) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampMain_closeFunc(0x39d49cUL, (void *)static_cast<void (*)(CMenuCampMain *)>(&CMenuCampMain_closeFunc));
