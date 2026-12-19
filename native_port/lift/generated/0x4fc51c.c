#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// comMemData @ 0x4fc51c

/* CCommonMemory_comMemData() */

undefined8 __thiscall CCommonMemory_comMemData(CCommonMemory *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x18);
}


static lift_fn_register lift_reg_CCommonMemory_comMemData(0x3fc51cUL, (void *)static_cast<undefined8 (*)(CCommonMemory *)>(&CCommonMemory_comMemData));
