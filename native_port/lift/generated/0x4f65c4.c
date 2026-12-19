#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// loadClut @ 0x4f65c4

/* XpPs1VRam_loadClut(PS1_RECT const*, unsigned int const*) */

undefined8 XpPs1VRam_loadClut(PS1_RECT *param_1,uint *param_2)

{
  XpPs1VRam_loadImage2(param_1,param_2);
  return 0;
}


static lift_fn_register lift_reg_XpPs1VRam_loadClut(0x3f65c4UL, (void *)static_cast<undefined8 (*)(PS1_RECT *, uint *)>(&XpPs1VRam_loadClut));
