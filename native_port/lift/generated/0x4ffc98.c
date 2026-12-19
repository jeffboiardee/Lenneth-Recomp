#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AfxSetApp @ 0x4ffc98

/* AfxSetApp(CPSApp*) */

void AfxSetApp(CPSApp *param_1)

{
  *(CPSApp **)&DAT_00d47bf8 = param_1;
  return;
}


static lift_fn_register lift_reg_AfxSetApp(0x3ffc98UL, (void *)static_cast<void (*)(CPSApp *)>(&AfxSetApp));
