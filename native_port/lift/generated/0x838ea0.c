#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x838ea0

/* cocos2d_Configuration_getInstance() */

long cocos2d_Configuration_getInstance(void)

{
  undefined *puVar1;
  long lVar2;
  Configuration *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_sharedConfiguration_00bc14e8, 0, 8);
  lVar2 = *(long *)lift_load(&PTR_s_sharedConfiguration_00bc14e8, 0, 8);
  if (lVar2 == 0) {
    self = (Configuration *)(lift_new(0x70));
    if (self != (Configuration *)0x0) {
                    /* try { // try from 00838ed4 to 00838edb has its CatchHandler @ 00838ef8 */
      cocos2d_Configuration_Configuration(self);
    }
    *(Configuration **)puVar1 = self;
    cocos2d_Configuration_init(self);
    lVar2 = *(long *)puVar1;
  }
  return lVar2;
}


static lift_fn_register lift_reg_cocos2d_Configuration_getInstance(0x738ea0UL, (void *)static_cast<long (*)()>(&cocos2d_Configuration_getInstance));
