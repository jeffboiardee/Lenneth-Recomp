#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5d1d34

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WldMap_WMFunc_initvars_init() */

extern "C" void WldMap_WMFunc_initvars_init(void)

{
  long lVar1;
  undefined2 uStack_2e;
  
  lVar1 = tpidr_el0;
  _DAT_00c095ec = (ulong)CONCAT22(uStack_2e,lift_load_arg(&DAT_00a115e8));
  uRam0000000000c095e4 = (decltype(uRam0000000000c095e4))lift_load(&_UNK_00a115e0, 0, 8);
  _DAT_00c095dc = (decltype(_DAT_00c095dc))lift_load(&_DAT_00a115d8, 0, 8);
  uRam0000000000c095f4 = 0;
  if (*(long *)(lVar1 + 0x28) != *(long *)(lVar1 + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WldMap_WMFunc_initvars_init(0x4d1d34UL, (void *)static_cast<void (*)()>(&WldMap_WMFunc_initvars_init));
