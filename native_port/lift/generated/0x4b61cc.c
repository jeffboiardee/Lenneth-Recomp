#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNowPos @ 0x4b61cc

/* LoopScrollAttachment_getNowPos() */

undefined4 __thiscall LoopScrollAttachment_getNowPos(LoopScrollAttachment *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x50);
}


static lift_fn_register lift_reg_LoopScrollAttachment_getNowPos(0x3b61ccUL, (void *)static_cast<undefined4 (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_getNowPos));
