#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getStep @ 0x405d2c

/* ss_Player_getStep() const */

undefined4 __thiscall ss_Player_getStep(Player *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x548);
}


static lift_fn_register lift_reg_ss_Player_getStep(0x305d2cUL, (void *)static_cast<undefined4 (*)(Player *)>(&ss_Player_getStep));
