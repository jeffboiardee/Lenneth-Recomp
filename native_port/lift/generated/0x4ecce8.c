#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BuffersSet @ 0x4ecce8

/* xpLibgpu_BuffersSet(unsigned int) */

void xpLibgpu_BuffersSet(uint param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  if (((int)param_1 < 0) || (*(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) == param_1)) {
    return;
  }
  *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = param_1;
  uVar1 = 0;
  puVar2 = (undefined4 *)lift_load(&PTR_g_offscreen_cap_fbo_00bc46f0, 0, 8);
  switch(param_1) {
  case 0:
  case 4:
    puVar2 = (undefined4 *)(*(undefined4 **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8));
    break;
  case 1:
    puVar2 = (undefined4 *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 8);
    break;
  case 2:
    puVar2 = (undefined4 *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0x10);
    break;
  case 3:
    break;
  case 5:
    goto switchD_004ecd40_caseD_5;
  default:
switchD_004ecd40_default:
    xpLibgpu_SetViewportByMode(param_1);
    return;
  }
  uVar1 = *puVar2;
switchD_004ecd40_caseD_5:
  glBindFramebuffer(0x8d40,uVar1);
  glGetError();
  goto switchD_004ecd40_default;
}


static lift_fn_register lift_reg_xpLibgpu_BuffersSet(0x3ecce8UL, (void *)static_cast<void (*)(uint)>(&xpLibgpu_BuffersSet));
