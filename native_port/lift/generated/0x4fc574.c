#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearScenarioBuffer @ 0x4fc574

/* CCommonMemory_clearScenarioBuffer() */

void __thiscall CCommonMemory_clearScenarioBuffer(CCommonMemory *self)

{
  memset(*(void **)(((unsigned char *)self) + 8),0,*(size_t *)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CCommonMemory_clearScenarioBuffer(0x3fc574UL, (void *)static_cast<void (*)(CCommonMemory *)>(&CCommonMemory_clearScenarioBuffer));
