#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// noCreateDialogBack @ 0x4bdefc

/* CommonDialog_noCreateDialogBack() */

void __thiscall CommonDialog_noCreateDialogBack(CommonDialog *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e0) = 0x1;
  return;
}


static lift_fn_register lift_reg_CommonDialog_noCreateDialogBack(0x3bdefcUL, (void *)static_cast<void (*)(CommonDialog *)>(&CommonDialog_noCreateDialogBack));
