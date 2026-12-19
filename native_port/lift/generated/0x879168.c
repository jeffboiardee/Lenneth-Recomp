#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x879168

/* cocos2d_GLProgramStateCache_getInstance() */

/* NOTE: hand-fixed: returns s_instance (Ghidra dropped the x0 result); C linkage like its engine_stubs.h declaration. */
extern "C" void *cocos2d_GLProgramStateCache_getInstance(void)

{
  undefined *puVar1;
  undefined8 *puVar2;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc00d8, 0, 8);
  if (*(long *)lift_load(&PTR_s_instance_00bc00d8, 0, 8) == 0) {
    puVar2 = (undefined8 *)(lift_new(0x28));
    if (puVar2 != (undefined8 *)0x0) {
      puVar2[1] = (undefined8)(0);
      *puVar2 = (undefined8)(0);
      puVar2[3] = (undefined8)(0);
      puVar2[2] = (undefined8)(0);
      *(undefined4 *)(puVar2 + 4) = 0x3f800000;
    }
    *(undefined8 **)puVar1 = puVar2;
  }
  return *(void **)puVar1;
}


static lift_fn_register lift_reg_cocos2d_GLProgramStateCache_getInstance(0x779168UL, (void *)static_cast<void *(*)(void)>(&cocos2d_GLProgramStateCache_getInstance));
