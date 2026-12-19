#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetTexWindow @ 0x4dbae8

/* xpLibgpu_SetTexWindow(DR_TWIN*, PS1_RECT*) */

void xpLibgpu_SetTexWindow(DR_TWIN *param_1,PS1_RECT *param_2)

{
  *(ulong *)param_1 = *(ulong *)param_1 & 0xfffffffffffffffc | 2;
  if (param_2 == (PS1_RECT *)0x0) {
    *(undefined4 *)(((unsigned char *)param_1) + 8) = 0;
    *(undefined4 *)(((unsigned char *)param_1) + 0xc) = 0;
    return;
  }
  *(uint *)(((unsigned char *)param_1) + 8) =
       (*(ushort *)param_2 & 0xf8) << 7 | (*(ushort *)(((unsigned char *)param_2) + 2) >> 3 & 0x1f) << 0xf |
       (uint)*(ushort *)(((unsigned char *)param_2) + 6) * -4 & 0x3e0 | -(uint)*(ushort *)(((unsigned char *)param_2) + 4) >> 3 & 0x1f |
       0xe2000000;
  *(undefined4 *)(((unsigned char *)param_1) + 0xc) = 0;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_SetTexWindow(0x3dbae8UL, (void *)static_cast<void (*)(DR_TWIN *, PS1_RECT *)>(&xpLibgpu_SetTexWindow));
