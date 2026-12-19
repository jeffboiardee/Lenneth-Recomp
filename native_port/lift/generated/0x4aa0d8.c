#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// term @ 0x4aa0d8

/* LiteDrawScreenFill_term() */

extern "C" void LiteDrawScreenFill_term(void)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)lift_load(&PTR_s_instance_00bc2730, 0, 8));
  *(undefined8 *)lift_load(&PTR_s_instance_00bc2730, 0, 8) = 0;
  if (plVar1 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x004aa0f8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x268), plVar1,1);
  return;
}


static lift_fn_register lift_reg_LiteDrawScreenFill_term(0x3aa0d8UL, (void *)static_cast<void (*)()>(&LiteDrawScreenFill_term));
