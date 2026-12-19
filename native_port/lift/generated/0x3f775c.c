#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_CPKManager_loadFileID @ 0x3f775c

undefined4 Lib_CPKManager_loadFileID(int param_1,int param_2,void **param_3)

{
  int iVar1;
  
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3448, 0, 8) & 1) == 0) &&
     (iVar1 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8)), iVar1 != 0)) {
                    /* try { // try from 003f77bc to 003f77c7 has its CatchHandler @ 003f77d8 */
    fine_lib_Lib_CPKManager_Lib_CPKManager((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8));
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
  }
  return fine_lib_Lib_CPKManager_loadFileID((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8),param_1,param_2,param_3);
}


static lift_fn_register lift_reg_Lib_CPKManager_loadFileID(0x2f775cUL, (void *)static_cast<undefined4 (*)(int, int, void **)>(&Lib_CPKManager_loadFileID));
