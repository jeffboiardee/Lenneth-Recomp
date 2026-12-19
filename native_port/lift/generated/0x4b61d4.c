#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// registPos @ 0x4b61d4

/* LoopScrollAttachment_registPos() */

void __thiscall LoopScrollAttachment_registPos(LoopScrollAttachment *self)

{
  *(undefined4 *)(((unsigned char *)self) + 0x70) = *(undefined4 *)(((unsigned char *)self) + 0x50);
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_registPos(0x3b61d4UL, (void *)static_cast<void (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_registPos));
