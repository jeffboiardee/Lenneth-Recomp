#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x86e178

/* cocos2d_GLProgramCache_destroyInstance() */

void cocos2d_GLProgramCache_destroyInstance(void)

{
  if ((Ref *)lift_load(&DAT_00d89f18, 0, 8) != (Ref *)0x0) {
    cocos2d_Ref_release((Ref *)lift_load(&DAT_00d89f18, 0, 8));
    *(uint64_t *)&DAT_00d89f18 = (uint64_t)((Ref *)0x0);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramCache_destroyInstance(0x76e178UL, (void *)static_cast<void (*)()>(&cocos2d_GLProgramCache_destroyInstance));
