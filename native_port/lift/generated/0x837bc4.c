#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCurrentPool @ 0x837bc4

/* lift_c_cocos2d_PoolManager_getCurrentPool() const */

undefined8 __thiscall cocos2d_PoolManager_getCurrentPool(PoolManager *self) LIFT_C_LABEL("cocos2d_PoolManager_getCurrentPool");
/* lift_c_cocos2d_PoolManager_getCurrentPool() const */

undefined8 __thiscall cocos2d_PoolManager_getCurrentPool(PoolManager *self)

{
  return *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + -8);
}


