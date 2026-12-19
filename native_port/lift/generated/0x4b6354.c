#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// autoScrollUpdate @ 0x4b6354

/* LoopScrollAttachment_autoScrollUpdate() */

undefined8 __thiscall LoopScrollAttachment_autoScrollUpdate(LoopScrollAttachment *self)

{
  if (((unsigned char *)self)[0x74] == (unsigned char)0x0) {
    return 0;
  }
  LoopScrollAttachment_update(self,0.0);
  return 1;
}


static lift_fn_register lift_reg_LoopScrollAttachment_autoScrollUpdate(0x3b6354UL, (void *)static_cast<undefined8 (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_autoScrollUpdate));
