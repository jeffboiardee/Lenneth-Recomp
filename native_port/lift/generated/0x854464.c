// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x854464

/* cocos2d_UserDefault_destroyInstance() */

void cocos2d_UserDefault_destroyInstance(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__userDefault_00bc55b8, 0, 8);
  if (*(long **)lift_load(&PTR__userDefault_00bc55b8, 0, 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)lift_load(&PTR__userDefault_00bc55b8, 0, 8) + 0x78), *(long **)lift_load(&PTR__userDefault_00bc55b8, 0, 8));
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_UserDefault_destroyInstance(0x754464UL, (void *)static_cast<void (*)()>(&cocos2d_UserDefault_destroyInstance));
