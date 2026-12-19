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
  *(uint32_t *)&DAT_00c0ce94 = (uint32_t)(0x1000);
  DAT_00c0ce90 = 0x80;
  *(uint16_t *)&DAT_00d51fdc = (uint16_t)(0);
  *(uint64_t *)&DAT_00d51fc0 = (uint64_t)(0);
  DAT_00d51fd0 = 0;
  *(uint16_t *)&DAT_00d51fb0 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51fb8 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51fac = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51fb4 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51fa8 = (uint16_t)(0);
  *(undefined2 *)lift_load(&PTR_cp_00bc0420, 0, 8) = 0;
  *(uint16_t *)&DAT_00d51fc8 = (uint16_t)(0);
  *(undefined2 *)puVar1 = 0;
  *(uint16_t *)&DAT_00d51f88 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51fa0 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d51f74 = (uint16_t)(0);
  *(uint64_t *)&DAT_00d51f90 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d51f98 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d520a8 = (uint32_t)(0);
  *(uint16_t *)&DAT_00d520dc = (uint16_t)(0);
  *(uint16_t *)&DAT_00d520e0 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d520e4 = (uint16_t)(0);
  *(uint32_t *)&DAT_00d51f78 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51f7c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51f80 = (uint32_t)(0);
  _DAT_00d51ffc = 0;
  _DAT_00d51ff4 = 0;
  _DAT_00d5200c = 0;
  _DAT_00d52004 = 0;
  *(uint64_t *)&DAT_00d52014 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d51ff0 = (uint32_t)(0);
  DAT_00d51fa4 = 0;
  *(uint32_t *)&DAT_00d51fcc = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51fe0 = (uint32_t)(0);
  DAT_00d51fe4 = 0;
  DAT_00d520ac = 0;
  *(uint32_t *)&DAT_00d51fe8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52090 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52094 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d5209c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d520a0 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d520a4 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52098 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51f84 = (uint32_t)(0);
  DAT_00d51fca = 0;
  DAT_00d51fd8 = 0;
  DAT_00d51fd9 = 0;
  DAT_00d51fec = 0;
  DAT_00d51fed = 0;
  *(uint32_t *)&DAT_00d520b8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51fd4 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_BtlMenu_initvars_init(0x4f00e0UL, (void *)static_cast<void (*)()>(&BtlMenu_initvars_init));
