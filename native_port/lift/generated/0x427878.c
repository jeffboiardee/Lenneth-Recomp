#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SoundPlay @ 0x427878

/* CMenuManager_SoundPlay(int) */

void CMenuManager_SoundPlay(int param_1)

{
  if (((uint)param_1 < 7) && (*(long *)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8) != 0)) {
    *(undefined4 *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bc3e28) + (long)param_1 * 4 + 0x38) = 1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_SoundPlay(0x327878UL, (void *)static_cast<void (*)(int)>(&CMenuManager_SoundPlay));
