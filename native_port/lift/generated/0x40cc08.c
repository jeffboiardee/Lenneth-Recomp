#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SimpleTree @ 0x40cc08

/* ss_SimpleTree_dtor() */

void __thiscall ss_SimpleTree_dtor(SimpleTree *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc0c90) + 0x10;
  if (*(SimpleTree **)(((unsigned char *)self) + 0x10) != (SimpleTree *)0x0) {
                    /* try { // try from 0040cc28 to 0040cc2b has its CatchHandler @ 0040cc34 */
    ss_SimpleTree_destroysub(self,*(SimpleTree **)(((unsigned char *)self) + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_ss_SimpleTree_dtor(0x30cc08UL, (void *)static_cast<void (*)(SimpleTree *)>(&ss_SimpleTree_dtor));
