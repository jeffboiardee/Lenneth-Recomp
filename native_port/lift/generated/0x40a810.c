#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isCustomShaderProgramEnabled @ 0x40a810

/* ss_CustomSprite_isCustomShaderProgramEnabled() const */

unsigned long __thiscall ss_CustomSprite_isCustomShaderProgramEnabled(CustomSprite *self)

{
  return ((unsigned char *)self)[0x4e0];
}


static lift_fn_register lift_reg_ss_CustomSprite_isCustomShaderProgramEnabled(0x30a810UL, (void *)static_cast<unsigned long (*)(CustomSprite *)>(&ss_CustomSprite_isCustomShaderProgramEnabled));
