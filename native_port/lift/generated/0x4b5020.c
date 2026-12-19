#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// scrollBarShowCheck @ 0x4b5020

/* LoopScrollAttachment_scrollBarShowCheck() */

bool __thiscall LoopScrollAttachment_scrollBarShowCheck(LoopScrollAttachment *self)

{
  return 0 < *(int *)(((unsigned char *)self) + 0x38);
}


static lift_fn_register lift_reg_LoopScrollAttachment_scrollBarShowCheck(0x3b5020UL, (void *)static_cast<bool (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_scrollBarShowCheck));
