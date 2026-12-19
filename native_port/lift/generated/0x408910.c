#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// animeResume @ 0x408910

/* ss_Player_animeResume() */

void __thiscall ss_Player_animeResume(Player *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x555) = 0x0;
  return;
}


static lift_fn_register lift_reg_ss_Player_animeResume(0x308910UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_animeResume));
