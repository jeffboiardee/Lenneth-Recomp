#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cc_fps_images_len @ 0x85fc50

undefined8 cc_fps_images_len(void)

{
  return 0x6ddf;
}


static lift_fn_register lift_reg_cc_fps_images_len(0x75fc50UL, (void *)static_cast<undefined8 (*)()>(&cc_fps_images_len));
