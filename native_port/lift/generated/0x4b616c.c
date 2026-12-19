#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkChangeEvent @ 0x4b616c

/* LoopScrollAttachment_checkChangeEvent() */

unsigned long __thiscall LoopScrollAttachment_checkChangeEvent(LoopScrollAttachment *self)

{
  return ((unsigned char *)self)[0x6c];
}


static lift_fn_register lift_reg_LoopScrollAttachment_checkChangeEvent(0x3b616cUL, (void *)static_cast<unsigned long (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_checkChangeEvent));
