#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x6f4210

/* cocos2d_FileUtils_getInstance() */

long * cocos2d_FileUtils_getInstance(void)

{
  undefined *puVar1;
  undefined *puVar2;
  FileUtils *self;
  ulong uVar3;
  long *plVar4;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_sharedFileUtils_00bc38f8, 0, 8);
  plVar4 = (long *)(*(long **)lift_load(&PTR_s_sharedFileUtils_00bc38f8, 0, 8));
  if (plVar4 == (long *)0x0) {
    self = (FileUtils *)(lift_new(0xb8));
    cocos2d_FileUtils_FileUtils(self);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1698, 0, 8);
    *(FileUtils **)puVar2 = self;
    *(undefined **)self = puVar1 + 0x10;
    uVar3 = (decltype(uVar3))cocos2d_FileUtilsAndroid_init((FileUtilsAndroid *)self);
    plVar4 = (long *)(*(long **)puVar2);
    if ((uVar3 & 1) == 0) {
      if (plVar4 != (long *)0x0) {
        lift_icall((void *)(*plVar4 + 8), plVar4);
      }
      plVar4 = (long *)0x0;
      *(undefined8 *)puVar2 = 0;
    }
  }
  return plVar4;
}


static lift_fn_register lift_reg_cocos2d_FileUtils_getInstance(0x5f4210UL, (void *)static_cast<long * (*)()>(&cocos2d_FileUtils_getInstance));
