#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUpdateFlag @ 0x405338

/* ss_SS5Manager_setUpdateFlag() */

void __thiscall ss_SS5Manager_setUpdateFlag(SS5Manager *self)

{
  if (((unsigned char *)self)[0x2d] == (unsigned char)0x0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x2c) = 0x1;
    return;
  }
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_setUpdateFlag(0x305338UL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_setUpdateFlag));
