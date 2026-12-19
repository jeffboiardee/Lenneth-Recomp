#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// _saveBinary @ 0x4a5650

/* _saveBinary(unsigned char*, int, char const*, int) */

void _saveBinary(uchar *param_1,int param_2,char *param_3,int param_4)

{
  int iVar1;
  
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2578, 0, 8) & 1) == 0) &&
     (iVar1 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2578, 0, 8)), iVar1 != 0)) {
                    /* try { // try from 004a56b8 to 004a56c3 has its CatchHandler @ 004a56f0 */
    Debugs_Debugs((Debugs *)lift_load(&PTR_singleton_00bc1a30, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Debugs_00bc4ec8, 0, 8),lift_load(&PTR_singleton_00bc1a30, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2578, 0, 8));
  }
  Debugs_saveBinary((Debugs *)lift_load(&PTR_singleton_00bc1a30, 0, 8),param_1,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg__saveBinary(0x3a5650UL, (void *)static_cast<void (*)(uchar *, int, char *, int)>(&_saveBinary));
