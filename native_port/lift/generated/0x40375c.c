#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRandomSeed @ 0x40375c

/* ss_getRandomSeed() */

int ss_getRandomSeed(void)

{
  undefined *puVar1;
  time_t tVar2;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_seedMakeID_00bc25c8, 0, 8);
  *(int *)lift_load(&PTR_seedMakeID_00bc25c8, 0, 8) = *(int *)lift_load(&PTR_seedMakeID_00bc25c8, 0, 8) + 1;
  tVar2 = time((time_t *)0x0);
  return *(int *)puVar1 + (int)tVar2;
}


static lift_fn_register lift_reg_ss_getRandomSeed(0x30375cUL, (void *)static_cast<int (*)()>(&ss_getRandomSeed));
