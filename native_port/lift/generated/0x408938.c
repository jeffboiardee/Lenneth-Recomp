#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPlayAnimeName @ 0x408938

/* ss_Player_getPlayAnimeName() const */

undefined8 * __thiscall ss_Player_getPlayAnimeName(Player *self)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)(&DAT_00c23550);
  if (*(long *)(((unsigned char *)self) + 0x518) != 0) {
    puVar1 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x518) + 0x18);
  }
  return puVar1;
}


static lift_fn_register lift_reg_ss_Player_getPlayAnimeName(0x308938UL, (void *)static_cast<undefined8 * (*)(Player *)>(&ss_Player_getPlayAnimeName));
