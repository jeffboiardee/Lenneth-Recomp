#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScenarioBuffer @ 0x4fc564

/* CCommonMemory_getScenarioBuffer() */

undefined8 __thiscall CCommonMemory_getScenarioBuffer(CCommonMemory *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 8);
}


static lift_fn_register lift_reg_CCommonMemory_getScenarioBuffer(0x3fc564UL, (void *)static_cast<undefined8 (*)(CCommonMemory *)>(&CCommonMemory_getScenarioBuffer));
