#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// VSync @ 0x4ef5f4

/* xpLibgpu_VSync(int) */

undefined4 xpLibgpu_VSync(int param_1)

{
  if (param_1 == 1) {
    return 0x400;
  }
  if (param_1 < 0) {
    return *(undefined4 *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x38);
  }
  return 0;
}


static lift_fn_register lift_reg_xpLibgpu_VSync(0x3ef5f4UL, (void *)static_cast<undefined4 (*)(int)>(&xpLibgpu_VSync));
