#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3f7338

/* fine_lib_Lib_CRIMovieManager_init(void const*, int, float, float, float, float) */

void __thiscall
fine_lib_Lib_CRIMovieManager_init(Lib_CRIMovieManager *self,void *param_1,int param_2,float param_3,float param_4,
          float param_5,float param_6)

{
  fine_lib_Lib_CRIMovieManager_init(self,param_1,param_2,param_3,param_4,param_5,param_6,*(Node **)lift_load(&PTR_singleton_00bc3060, 0, 8),0);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_init(0x2f7338UL, (void *)static_cast<void (*)(Lib_CRIMovieManager *, void *, int, float, float, float, float)>(&fine_lib_Lib_CRIMovieManager_init));
