#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMultiInputTouchNum @ 0x402394

/* fine_lib_Lib_MultiInput_getMultiInputTouchNum() */

char __thiscall fine_lib_Lib_MultiInput_getMultiInputTouchNum(Lib_MultiInput *self)

{
  undefined8 *puVar1;
  char cVar2;
  
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x20));
  cVar2 = (~-((int)*puVar1 == 0) & 1U) + (~-((int)((ulong)*puVar1 >> 0x20) == 0) & 1U) +
          (~-((int)(intptr_t)puVar1[1] == 0) & 1U) + (~-((int)((ulong)puVar1[1] >> 0x20) == 0) & 1U);
  if (*(int *)(puVar1 + 2) != 0) {
    cVar2 = cVar2 + '\x01';
  }
  return cVar2;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_getMultiInputTouchNum(0x302394UL, (void *)static_cast<char (*)(Lib_MultiInput *)>(&fine_lib_Lib_MultiInput_getMultiInputTouchNum));
