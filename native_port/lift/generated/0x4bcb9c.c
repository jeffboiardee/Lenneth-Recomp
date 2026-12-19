#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeLineText @ 0x4bcb9c

/* CommonDialog_changeLineText(int, char const*) */

void CommonDialog_changeLineText(int param_1,char *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x004bcba8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)((ulong)(uint)param_1 + 0x260) + 0x20), *(long **)((ulong)(uint)param_1 + 0x260));
  return;
}


static lift_fn_register lift_reg_CommonDialog_changeLineText(0x3bcb9cUL, (void *)static_cast<void (*)(int, char *)>(&CommonDialog_changeLineText));
