#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5f00e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlMenu_initvars_init() */

extern "C" void BtlMenu_initvars_init(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_oldcp_00bc1040, 0, 8);
  DAT_00c0ce94 = 0x1000;
  DAT_00c0ce90 = 0x80;
  DAT_00d51fdc = 0;
  DAT_00d51fc0 = 0;
  DAT_00d51fd0 = 0;
  DAT_00d51fb0 = 0;
  DAT_00d51fb8 = 0;
  DAT_00d51fac = 0;
  DAT_00d51fb4 = 0;
  DAT_00d51fa8 = 0;
  *(undefined2 *)lift_load(&PTR_cp_00bc0420, 0, 8) = 0;
  DAT_00d51fc8 = 0;
  *(undefined2 *)puVar1 = 0;
  DAT_00d51f88 = 0;
  DAT_00d51fa0 = 0;
  DAT_00d51f74 = 0;
  DAT_00d51f90 = 0;
  DAT_00d51f98 = 0;
  DAT_00d520a8 = 0;
  DAT_00d520dc = 0;
  DAT_00d520e0 = 0;
  DAT_00d520e4 = 0;
  DAT_00d51f78 = 0;
  DAT_00d51f7c = 0;
  DAT_00d51f80 = 0;
  _DAT_00d51ffc = 0;
  _DAT_00d51ff4 = 0;
  _DAT_00d5200c = 0;
  _DAT_00d52004 = 0;
  DAT_00d52014 = 0;
  DAT_00d51ff0 = 0;
  DAT_00d51fa4 = 0;
  DAT_00d51fcc = 0;
  DAT_00d51fe0 = 0;
  DAT_00d51fe4 = 0;
  DAT_00d520ac = 0;
  DAT_00d51fe8 = 0;
  DAT_00d52090 = 0;
  DAT_00d52094 = 0;
  DAT_00d5209c = 0;
  DAT_00d520a0 = 0;
  DAT_00d520a4 = 0;
  DAT_00d52098 = 0;
  DAT_00d51f84 = 0;
  DAT_00d51fca = 0;
  DAT_00d51fd8 = 0;
  DAT_00d51fd9 = 0;
  DAT_00d51fec = 0;
  DAT_00d51fed = 0;
  DAT_00d520b8 = 0;
  DAT_00d51fd4 = 0;
  return;
}


static lift_fn_register lift_reg_BtlMenu_initvars_init(0x4f00e0UL, (void *)static_cast<void (*)()>(&BtlMenu_initvars_init));
