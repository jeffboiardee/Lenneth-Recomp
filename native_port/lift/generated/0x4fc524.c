#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// actionData @ 0x4fc524

/* CCommonMemory_actionData(unsigned long) */

long __thiscall CCommonMemory_actionData(CCommonMemory *self,ulong param_1)

{
  return *(long *)(((unsigned char *)self) + 0x28) + param_1 * 0x140;
}


static lift_fn_register lift_reg_CCommonMemory_actionData(0x3fc524UL, (void *)static_cast<long (*)(CCommonMemory *, ulong)>(&CCommonMemory_actionData));
