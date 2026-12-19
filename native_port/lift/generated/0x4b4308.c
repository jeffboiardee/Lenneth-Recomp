#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getClipNode @ 0x4b4308

/* ScrollModule_getClipNode() */

undefined8 __thiscall ScrollModule_getClipNode(ScrollModule *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x98);
}


static lift_fn_register lift_reg_ScrollModule_getClipNode(0x3b4308UL, (void *)static_cast<undefined8 (*)(ScrollModule *)>(&ScrollModule_getClipNode));
