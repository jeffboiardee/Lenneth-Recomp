#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateInit2_ @ 0x3c3970

void inflateInit2_(void)

{
  lift_icall((void *)&PTR_inflateInit2__00bb5548);
  return;
}


