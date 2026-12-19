#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLoopScrollAttachment @ 0x4b4fe0

/* ScrollModule_getLoopScrollAttachment() */

undefined8 __thiscall ScrollModule_getLoopScrollAttachment(ScrollModule *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0xa0);
}


static lift_fn_register lift_reg_ScrollModule_getLoopScrollAttachment(0x3b4fe0UL, (void *)static_cast<undefined8 (*)(ScrollModule *)>(&ScrollModule_getLoopScrollAttachment));
