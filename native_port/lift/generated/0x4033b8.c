#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// loadFileID @ 0x4033b8

/* fine_lib_Lib_CPKManager_loadFileID(int, int, void**) */

undefined4 __thiscall
fine_lib_Lib_CPKManager_loadFileID(Lib_CPKManager *self,int param_1,int param_2,void **param_3)

{
  return fine_lib_Lib_CPKManager_loadFileIDsub(self,param_1,param_2,param_3,false);
}


static lift_fn_register lift_reg_fine_lib_Lib_CPKManager_loadFileID(0x3033b8UL, (void *)static_cast<undefined4 (*)(Lib_CPKManager *, int, int, void **)>(&fine_lib_Lib_CPKManager_loadFileID));
