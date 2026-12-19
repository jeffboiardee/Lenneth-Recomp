#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLineAuto @ 0x4bcbac

/* CommonDialog_addLineAuto(char const* const*, float, float, unsigned int, float, unsigned int,
   int) */

void CommonDialog_addLineAuto(char **param_1,float param_2,float param_3,uint param_4,float param_5,uint param_6,
               int param_7)

{
                    /* WARNING: Could not recover jumptable at 0x004bcbb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)param_1[0x4c] + 0x18), param_1[0x4c],param_4,param_6,param_7);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addLineAuto(0x3bcbacUL, (void *)static_cast<void (*)(char **, float, float, uint, float, uint, int)>(&CommonDialog_addLineAuto));
