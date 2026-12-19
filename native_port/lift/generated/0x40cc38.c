#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SimpleTree @ 0x40cc38

/* ss_SimpleTree_dtor() */

void __thiscall ss_SimpleTree_dtor__0x40cc38(SimpleTree *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc0c90) + 0x10;
  if (*(SimpleTree **)(((unsigned char *)self) + 0x10) != (SimpleTree *)0x0) {
                    /* try { // try from 0040cc60 to 0040cc67 has its CatchHandler @ 0040cc78 */
    ss_SimpleTree_destroysub(self,*(SimpleTree **)(((unsigned char *)self) + 0x10));
  }
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SimpleTree_dtor__0x40cc38(0x30cc38UL, (void *)static_cast<void (*)(SimpleTree *)>(&ss_SimpleTree_dtor__0x40cc38));
