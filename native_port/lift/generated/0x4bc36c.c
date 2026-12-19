#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// close @ 0x4bc36c

/* CommonDialog_close(int) */

void __thiscall CommonDialog_close(CommonDialog *self,int param_1)

{
  *(undefined4 *)self = 4;
  *(int *)(((unsigned char *)self) + 0x3c) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x30), *(long **)(((unsigned char *)self) + 0x260));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x250) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x252) = 0x0;
  return;
}


static lift_fn_register lift_reg_CommonDialog_close(0x3bc36cUL, (void *)static_cast<void (*)(CommonDialog *, int)>(&CommonDialog_close));
