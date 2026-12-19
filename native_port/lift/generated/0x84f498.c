#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// autorelease @ 0x84f498

/* cocos2d_Ref_autorelease() */

Ref * __thiscall cocos2d_Ref_autorelease(Ref *self)

{
  PoolManager *this_00;
  AutoreleasePool *this_01;
  
  this_00 = (PoolManager *)cocos2d_PoolManager_getInstance();
  this_01 = (AutoreleasePool *)cocos2d_PoolManager_getCurrentPool(this_00);
  cocos2d_AutoreleasePool_addObject(this_01,self);
  return self;
}


static lift_fn_register lift_reg_cocos2d_Ref_autorelease(0x74f498UL, (void *)static_cast<Ref * (*)(Ref *)>(&cocos2d_Ref_autorelease));
