#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_consume_input @ 0x3cda00

void thunk_0x3cda00__0x3cda00(void);
void thunk_0x3cda00__0x3cda00(void)

{
  lift_icall((void *)&PTR_jpeg_consume_input_00bba590);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cda00(0x2cda00UL, (void *)static_cast<void (*)()>(&thunk_0x3cda00__0x3cda00));
