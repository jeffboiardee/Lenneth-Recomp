#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getStringNum @ 0x4aba58

/* FLabel_getStringNum() const */

ulong __thiscall FLabel_getStringNum(FLabel *self)

{
  return (ulong)(*(long *)(((unsigned char *)self) + 8) - *(long *)self) >> 3;
}


static lift_fn_register lift_reg_FLabel_getStringNum(0x3aba58UL, (void *)static_cast<ulong (*)(FLabel *)>(&FLabel_getStringNum));
