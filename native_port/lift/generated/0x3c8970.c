#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_available @ 0x3c8970

void thunk_0x3c8970__0x3c8970(void);
void thunk_0x3c8970__0x3c8970(void)

{
  lift_icall((void *)&PTR_jpeg_mem_available_00bb7d48);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8970(0x2c8970UL, (void *)static_cast<void (*)()>(&thunk_0x3c8970__0x3c8970));
