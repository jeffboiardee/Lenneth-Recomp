#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsTriggered @ 0x3e806c

/* CSprSSBP_StInfoSSAE_IsTriggered() */

bool __thiscall CSprSSBP_StInfoSSAE_IsTriggered(StInfoSSAE *self)

{
  if ((((unsigned char *)self)[6] == (unsigned char)0x0) || (((unsigned char *)self)[5] == (unsigned char)0x0)) {
    return false;
  }
  return ((unsigned char *)self)[0x10] != (unsigned char)0x0;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_IsTriggered(0x2e806cUL, (void *)static_cast<bool (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_IsTriggered));
