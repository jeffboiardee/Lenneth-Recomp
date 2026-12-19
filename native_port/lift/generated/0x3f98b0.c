#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// release @ 0x3f98b0

/* fine_lib_Lib_PurchaseManager_release() */

void __thiscall fine_lib_Lib_PurchaseManager_release(Lib_PurchaseManager *self)

{
  int iVar1;
  
  if (((PTR_singleton_00bc0430 & 1) == 0) &&
     (iVar1 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar1 != 0)) {
                    /* try { // try from 003f98f0 to 003f98fb has its CatchHandler @ 003f9928 */
    fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
  }
  fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_release(0x2f98b0UL, (void *)static_cast<void (*)(Lib_PurchaseManager *)>(&fine_lib_Lib_PurchaseManager_release));
