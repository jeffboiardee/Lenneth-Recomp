#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~LoopScrollAttachment @ 0x4b5fbc

/* LoopScrollAttachment_dtor() */

void __thiscall LoopScrollAttachment_dtor(LoopScrollAttachment *self)

{
  void *pvVar1;
  
  pvVar1 = *(void **)(((unsigned char *)self) + 8);
  *(void **)(((unsigned char *)self) + 0x10) = pvVar1;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x10) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_dtor(0x3b5fbcUL, (void *)static_cast<void (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_dtor));
