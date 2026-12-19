#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// uncompress @ 0x3ba160

void thunk_0x3ba160__0x3ba160(void);
void thunk_0x3ba160__0x3ba160(void)

{
  lift_icall((void *)&PTR_uncompress_00bb0940);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba160(0x2ba160UL, (void *)static_cast<void (*)()>(&thunk_0x3ba160__0x3ba160));
