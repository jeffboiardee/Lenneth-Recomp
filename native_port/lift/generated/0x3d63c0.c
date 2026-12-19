#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_open_backing_store @ 0x3d63c0

void thunk_0x3d63c0__0x3d63c0(void);
void thunk_0x3d63c0__0x3d63c0(void)

{
  lift_icall((void *)&PTR_jpeg_open_backing_store_00bbea70);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d63c0(0x2d63c0UL, (void *)static_cast<void (*)()>(&thunk_0x3d63c0__0x3d63c0));
