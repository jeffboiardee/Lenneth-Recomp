#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsMapBuffer @ 0x839040

/* cocos2d_Configuration_supportsMapBuffer() const */

unsigned long __thiscall cocos2d_Configuration_supportsMapBuffer(Configuration *self)

{
  return ((unsigned char *)self)[0x1c];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsMapBuffer(0x739040UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsMapBuffer));
