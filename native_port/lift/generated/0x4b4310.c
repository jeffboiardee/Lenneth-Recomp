#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearAll @ 0x4b4310

/* ScrollModule_clearAll() */

void __thiscall ScrollModule_clearAll(ScrollModule *self)

{
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x98) + 0x288), *(long **)(((unsigned char *)self) + 0x98));
  *(undefined4 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = *(undefined8 *)(((unsigned char *)self) + 0x48);
  *(undefined8 *)(((unsigned char *)self) + 0x68) = *(undefined8 *)(((unsigned char *)self) + 0x60);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = *(undefined8 *)(((unsigned char *)self) + 0x78);
  return;
}


static lift_fn_register lift_reg_ScrollModule_clearAll(0x3b4310UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_clearAll));
