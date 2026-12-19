#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroysub @ 0x40cc7c

/* ss_SimpleTree_destroysub(SimpleTree*) */

void __thiscall ss_SimpleTree_destroysub(SimpleTree *self,SimpleTree *param_1)

{
  SimpleTree *pSVar1;
  
  pSVar1 = (SimpleTree *)(*(SimpleTree **)(((unsigned char *)param_1) + 0x10));
  if (pSVar1 != (SimpleTree *)0x0) {
    ss_SimpleTree_destroysub(self,pSVar1);
  }
  if (*(SimpleTree **)(((unsigned char *)param_1) + 0x20) != (SimpleTree *)0x0) {
    ss_SimpleTree_destroysub(self,*(SimpleTree **)(((unsigned char *)param_1) + 0x20));
  }
  *(undefined8 *)(((unsigned char *)param_1) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)param_1) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)param_1) + 0x20) = 0;
                    /* WARNING: Could not recover jumptable at 0x0040ccd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 8), param_1);
  return;
}


static lift_fn_register lift_reg_ss_SimpleTree_destroysub(0x30cc7cUL, (void *)static_cast<void (*)(SimpleTree *, SimpleTree *)>(&ss_SimpleTree_destroysub));
