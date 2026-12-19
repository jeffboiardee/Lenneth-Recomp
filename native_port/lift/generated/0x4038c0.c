#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ResourceManager @ 0x4038c0

/* ss_ResourceManager_dtor() */

void __thiscall ss_ResourceManager_dtor(ResourceManager *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1bd0) + 0x10;
                    /* try { // try from 004038e0 to 004038e3 has its CatchHandler @ 00403900 */
  ss_ResourceManager_removeAllData(self);
  lift_tree_destroy((void
             *)(((unsigned char *)self) + 0x10),*(__tree_node **)(((unsigned char *)self) + 0x18));
  cocos2d_Ref_dtor((Ref *)self);
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_dtor(0x3038c0UL, (void *)static_cast<void (*)(ResourceManager *)>(&ss_ResourceManager_dtor));
