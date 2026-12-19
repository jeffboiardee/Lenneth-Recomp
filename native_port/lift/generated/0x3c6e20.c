#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateEnd @ 0x3c6e20

void inflateEnd(void)

{
  lift_icall((void *)&PTR_inflateEnd_00bb6fa0);
  return;
}


