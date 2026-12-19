#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CDebug @ 0x4fa084

/* CDebug_CDebug() */

void __thiscall CDebug_CDebug(CDebug *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3a00) + 0x10;
  return;
}


static lift_fn_register lift_reg_CDebug_CDebug(0x3fa084UL, (void *)static_cast<void (*)(CDebug *)>(&CDebug_CDebug));
