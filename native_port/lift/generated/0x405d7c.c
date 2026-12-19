#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isFrameSkipEnabled @ 0x405d7c

/* ss_Player_isFrameSkipEnabled() const */

unsigned long __thiscall ss_Player_isFrameSkipEnabled(Player *self)

{
  return ((unsigned char *)self)[0x540];
}


static lift_fn_register lift_reg_ss_Player_isFrameSkipEnabled(0x305d7cUL, (void *)static_cast<unsigned long (*)(Player *)>(&ss_Player_isFrameSkipEnabled));
