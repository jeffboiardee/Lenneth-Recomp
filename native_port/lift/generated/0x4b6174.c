#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTopLeftIndex @ 0x4b6174

/* LoopScrollAttachment_getTopLeftIndex() */

undefined4 __thiscall LoopScrollAttachment_getTopLeftIndex(LoopScrollAttachment *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x44);
}


static lift_fn_register lift_reg_LoopScrollAttachment_getTopLeftIndex(0x3b6174UL, (void *)static_cast<undefined4 (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_getTopLeftIndex));
