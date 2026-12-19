#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isPlaying @ 0x40ae6c

/* ss_Player_isPlaying() const */

unsigned long __thiscall ss_Player_isPlaying(Player *self)

{
  return ((unsigned char *)self)[0x554];
}


static lift_fn_register lift_reg_ss_Player_isPlaying(0x30ae6cUL, (void *)static_cast<unsigned long (*)(Player *)>(&ss_Player_isPlaying));
