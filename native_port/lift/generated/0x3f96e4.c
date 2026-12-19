#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setRestoreInitChk @ 0x3f96e4

/* fine_lib_Lib_PurchaseManager_setRestoreInitChk(int) */

Lib_PurchaseManager * __thiscall
fine_lib_Lib_PurchaseManager_setRestoreInitChk(Lib_PurchaseManager *self,int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  Lib_PurchaseManager *pLVar4;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_singleton_00bc0430, 0, 8);
  if (param_1 == 0) {
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (self = (Lib_PurchaseManager *)__cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), (long)(uintptr_t)self != 0))
    {
                    /* try { // try from 003f9758 to 003f9763 has its CatchHandler @ 003f9828 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      self = (Lib_PurchaseManager *)__cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5eb8, 0, 8);
    if ((*(unsigned char **)&PTR_singleton_00bc5eb8)[0xb0] != '\0') {
      if (((*puVar1 & 1) == 0) && (iVar3 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar3 != 0))
      {
                    /* try { // try from 003f97a0 to 003f97ab has its CatchHandler @ 003f9824 */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      puVar2[1] = 0;
      if (((*puVar1 & 1) == 0) && (iVar3 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar3 != 0))
      {
                    /* try { // try from 003f97e8 to 003f97f3 has its CatchHandler @ 003f9820 */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      pLVar4 = (Lib_PurchaseManager *)
               fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      return pLVar4;
    }
  }
  return self;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_setRestoreInitChk(0x2f96e4UL, (void *)static_cast<Lib_PurchaseManager * (*)(Lib_PurchaseManager *, int)>(&fine_lib_Lib_PurchaseManager_setRestoreInitChk));
