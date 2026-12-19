#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// partyData @ 0x4fc554

/* CCommonMemory_partyData(unsigned long) */

long __thiscall CCommonMemory_partyData(CCommonMemory *self,ulong param_1)

{
  return *(long *)(((unsigned char *)self) + 0x68) + param_1 * 0xec;
}


static lift_fn_register lift_reg_CCommonMemory_partyData(0x3fc554UL, (void *)static_cast<long (*)(CCommonMemory *, ulong)>(&CCommonMemory_partyData));
