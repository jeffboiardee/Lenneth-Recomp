#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLocation @ 0x8542fc

/* cocos2d_Touch_getLocation() const */

void cocos2d_Touch_getLocation(void)

{
  Vec2 *pVVar1;
  
  pVVar1 = (Vec2 *)Director_getInstance();
  Director_convertToGL(pVVar1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Touch_getLocation(0x7542fcUL, (void *)static_cast<void (*)()>(&cocos2d_Touch_getLocation));
