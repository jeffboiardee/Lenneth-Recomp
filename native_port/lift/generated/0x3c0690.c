#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// crc32 @ 0x3c0690

void thunk_0x3c0690__0x3c0690(void);
void thunk_0x3c0690__0x3c0690(void)

{
  lift_icall((void *)&PTR_crc32_00bb3bd8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0690(0x2c0690UL, (void *)static_cast<void (*)()>(&thunk_0x3c0690__0x3c0690));
