#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChangeCount @ 0x4b617c

/* LoopScrollAttachment_getChangeCount() */

undefined4 __thiscall LoopScrollAttachment_getChangeCount(LoopScrollAttachment *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x40);
}


static lift_fn_register lift_reg_LoopScrollAttachment_getChangeCount(0x3b617cUL, (void *)static_cast<undefined4 (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_getChangeCount));
