#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetButtonList @ 0x4b4718

/* ScrollModule_resetButtonList() */

void __thiscall ScrollModule_resetButtonList(ScrollModule *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0x50) = *(undefined8 *)(((unsigned char *)self) + 0x48);
  *(undefined8 *)(((unsigned char *)self) + 0x68) = *(undefined8 *)(((unsigned char *)self) + 0x60);
  return;
}


static lift_fn_register lift_reg_ScrollModule_resetButtonList(0x3b4718UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_resetButtonList));
