#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FResetGraph @ 0x4f9560

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* FResetGraph() */

extern "C" void FResetGraph(void)

{
  xpLibgpu_ClearOTag((ulong *)&DAT_00d46550,1);
  return;
}


static lift_fn_register lift_reg_FResetGraph(0x3f9560UL, (void *)static_cast<void (*)()>(&FResetGraph));
