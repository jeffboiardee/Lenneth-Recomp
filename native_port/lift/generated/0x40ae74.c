#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isPause @ 0x40ae74

/* ss_Player_isPause() const */

unsigned long __thiscall ss_Player_isPause(Player *self)

{
  return ((unsigned char *)self)[0x555];
}


static lift_fn_register lift_reg_ss_Player_isPause(0x30ae74UL, (void *)static_cast<unsigned long (*)(Player *)>(&ss_Player_isPause));
