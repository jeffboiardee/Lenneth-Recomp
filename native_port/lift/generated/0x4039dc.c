#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ResourceManager @ 0x4039dc

/* ss_ResourceManager_dtor() */

void __thiscall ss_ResourceManager_dtor__0x4039dc(ResourceManager *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1bd0) + 0x10;
                    /* try { // try from 004039fc to 004039ff has its CatchHandler @ 00403a24 */
  ss_ResourceManager_removeAllData(self);
  lift_tree_destroy((void
             *)(((unsigned char *)self) + 0x10),*(__tree_node **)(((unsigned char *)self) + 0x18));
  cocos2d_Ref_dtor((Ref *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_dtor__0x4039dc(0x3039dcUL, (void *)static_cast<void (*)(ResourceManager *)>(&ss_ResourceManager_dtor__0x4039dc));
