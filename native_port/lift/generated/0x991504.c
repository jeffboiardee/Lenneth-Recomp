#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_open_backing_store @ 0x991504

void lift_c_jpeg_open_backing_store(long *param_1) LIFT_C_LABEL("jpeg_open_backing_store");
void lift_c_jpeg_open_backing_store(long *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  *(undefined4 *)(puVar1 + 5) = 0x33;
  lift_fcall((unsigned long)(*puVar1));
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_open_backing_store_891504(0x891504UL, (void *)static_cast<void (*)(long *)>(&lift_c_jpeg_open_backing_store));
