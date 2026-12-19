#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsLongTap @ 0x3e80bc

/* CSprSSBP_StInfoSSAE_IsLongTap() */

bool __thiscall CSprSSBP_StInfoSSAE_IsLongTap(StInfoSSAE *self)

{
  if ((((unsigned char *)self)[6] == (unsigned char)0x0) || (((unsigned char *)self)[5] == (unsigned char)0x0)) {
    return false;
  }
  return ((unsigned char *)self)[0xf] != (unsigned char)0x0;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_IsLongTap(0x2e80bcUL, (void *)static_cast<bool (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_IsLongTap));
