#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPlayPackName @ 0x408920

/* ss_Player_getPlayPackName() const */

undefined8 * __thiscall ss_Player_getPlayPackName(Player *self)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)(&DAT_00c23550);
  if (*(undefined8 **)(((unsigned char *)self) + 0x518) != (undefined8 *)0x0) {
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x518));
  }
  return puVar1;
}


static lift_fn_register lift_reg_ss_Player_getPlayPackName(0x308920UL, (void *)static_cast<undefined8 * (*)(Player *)>(&ss_Player_getPlayPackName));
