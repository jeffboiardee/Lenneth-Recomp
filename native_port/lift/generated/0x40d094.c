#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addSiblingEnd @ 0x40d094

/* ss_SimpleTree_addSiblingEnd(SimpleTree*) */

void __thiscall ss_SimpleTree_addSiblingEnd(SimpleTree *self,SimpleTree *param_1)

{
  if (*(SimpleTree **)(((unsigned char *)self) + 0x20) == (SimpleTree *)0x0) {
    *(SimpleTree **)(((unsigned char *)param_1) + 0x18) = self;
    *(SimpleTree **)(((unsigned char *)self) + 0x20) = param_1;
  }
  else {
    ss_SimpleTree_addSiblingEnd(*(SimpleTree **)(((unsigned char *)self) + 0x20),param_1);
  }
  *(undefined8 *)(((unsigned char *)param_1) + 8) = *(undefined8 *)(((unsigned char *)self) + 8);
  return;
}


static lift_fn_register lift_reg_ss_SimpleTree_addSiblingEnd(0x30d094UL, (void *)static_cast<void (*)(SimpleTree *, SimpleTree *)>(&ss_SimpleTree_addSiblingEnd));
