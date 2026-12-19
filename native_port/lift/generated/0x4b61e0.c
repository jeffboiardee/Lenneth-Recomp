#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// attachRegistPos @ 0x4b61e0

/* LoopScrollAttachment_attachRegistPos() */

void __thiscall LoopScrollAttachment_attachRegistPos(LoopScrollAttachment *self)

{
  LoopScrollAttachment_forceTop(self);
  LoopScrollAttachment_update(self,*(float *)(((unsigned char *)self) + 0x70));
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_attachRegistPos(0x3b61e0UL, (void *)static_cast<void (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_attachRegistPos));
