#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FileUtilsAndroid @ 0x6f430c

/* cocos2d_FileUtilsAndroid_dtor() */

void __thiscall cocos2d_FileUtilsAndroid_dtor(FileUtilsAndroid *self)

{
  undefined *puVar1;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1698) + 0x10;
  puVar1 = (decltype(puVar1))lift_load(&PTR_obbfile_00bc53a8, 0, 8);
  if (*(long **)lift_load(&PTR_obbfile_00bc53a8, 0, 8) != (long *)0x0) {
    { long *obb = *(long **)puVar1; lift_icall((void *)*(long *)(*obb + 8), (void *)obb); }  // virtual dtor (slot 1) on the obb file
    *(undefined8 *)puVar1 = 0;
  }
  cocos2d_FileUtils_dtor((FileUtils *)self);
  lift_delete(self);
  return;
}

static lift_fn_register lift_reg_cocos2d_FileUtilsAndroid_dtor_5f430c(0x5f430cUL, (void *)static_cast<void (*)(FileUtilsAndroid *)>(&cocos2d_FileUtilsAndroid_dtor));
