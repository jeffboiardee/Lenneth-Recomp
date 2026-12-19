#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAttributeRef @ 0x40a404

/* ss_CustomSprite_getAttributeRef() */

CustomSprite * __thiscall ss_CustomSprite_getAttributeRef(CustomSprite *self)

{
  return (CustomSprite *)(((unsigned char *)self) + 0x404);
}


static lift_fn_register lift_reg_ss_CustomSprite_getAttributeRef(0x30a404UL, (void *)static_cast<CustomSprite * (*)(CustomSprite *)>(&ss_CustomSprite_getAttributeRef));
