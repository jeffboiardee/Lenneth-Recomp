#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// vpPspTitleTransPosGet @ 0x6ece6c

/* Title_vpPspTitleTransPosGet(unsigned int) */

undefined * Title_vpPspTitleTransPosGet(uint param_1)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)(&UNK_00a1abdc + (ulong)param_1 * 8);
  if (2 < param_1) {
    puVar1 = (undefined *)0x0;
  }
  return puVar1;
}


static lift_fn_register lift_reg_Title_vpPspTitleTransPosGet(0x5ece6cUL, (void *)static_cast<undefined * (*)(uint)>(&Title_vpPspTitleTransPosGet));
