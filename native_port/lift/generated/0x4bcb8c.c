#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLine @ 0x4bcb8c

/* CommonDialog_addLine(char const*, float, float, unsigned int, float, unsigned int, int, int) */

void CommonDialog_addLine(char *param_1,float param_2,float param_3,uint param_4,float param_5,uint param_6,
               int param_7,int param_8)

{
                    /* WARNING: Could not recover jumptable at 0x004bcb98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(param_1 + 0x260) + 0x10), *(long **)(param_1 + 0x260),param_4,param_6,param_7,param_8);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addLine(0x3bcb8cUL, (void *)static_cast<void (*)(char *, float, float, uint, float, uint, int, int)>(&CommonDialog_addLine));
