#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsShareableVAO @ 0x839038

/* cocos2d_Configuration_supportsShareableVAO() const */

undefined8 cocos2d_Configuration_supportsShareableVAO(void)

{
  return 0;
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsShareableVAO(0x739038UL, (void *)static_cast<undefined8 (*)()>(&cocos2d_Configuration_supportsShareableVAO));
