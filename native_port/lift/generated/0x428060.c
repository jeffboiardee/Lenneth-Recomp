#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsMenuOptionLicense @ 0x428060

/* CMenuManager_IsMenuOptionLicense() */

undefined1 CMenuManager_IsMenuOptionLicense(void)

{
  return (*(unsigned char *)lift_load(&PTR_s_alive_00bc3360, 0, 8));
}


static lift_fn_register lift_reg_CMenuManager_IsMenuOptionLicense(0x328060UL, (void *)static_cast<undefined1 (*)()>(&CMenuManager_IsMenuOptionLicense));
