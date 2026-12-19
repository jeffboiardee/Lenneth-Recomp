#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// attachPos @ 0x4b6320

/* LoopScrollAttachment_attachPos(float) */

void __thiscall LoopScrollAttachment_attachPos(LoopScrollAttachment *self,float param_1)

{
  LoopScrollAttachment_forceTop(self);
  LoopScrollAttachment_update(self,param_1);
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_attachPos(0x3b6320UL, (void *)static_cast<void (*)(LoopScrollAttachment *, float)>(&LoopScrollAttachment_attachPos));
