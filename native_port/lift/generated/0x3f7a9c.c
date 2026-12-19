#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_CRIMovieManager_init @ 0x3f7a9c

void Lib_CRIMovieManager_init__0x3f7a9c
               (float param_1,float param_2,float param_3,float param_4,void *param_5,int param_6)

{
  undefined *puVar1;
  int iVar2;
  
  if ((*(unsigned char *)lift_load(&PTR_singleton_00bc3e80, 0, 8) & 1) == 0) {
    iVar2 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3e80, 0, 8));
    puVar1 = (decltype(puVar1))lift_load(&PTR_singleton_00bc50c8, 0, 8);
    if (iVar2 != 0) {
      *(undefined8 *)((*(unsigned char **)&PTR_singleton_00bc50c8) + 8) = 0;
      *(undefined8 *)puVar1 = 0;
      *(undefined8 *)(puVar1 + 0x18) = 0;
      *(undefined8 *)(puVar1 + 0x10) = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_CRIMovieManager_00bc3140, 0, 8),puVar1,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc3e80, 0, 8));
    }
  }
  fine_lib_Lib_CRIMovieManager_init((Lib_CRIMovieManager *)lift_load(&PTR_singleton_00bc50c8, 0, 8),param_5,param_6,param_1,param_2,param_3,
             param_4);
  return;
}


static lift_fn_register lift_reg_Lib_CRIMovieManager_init(0x2f7a9cUL, (void *)static_cast<void (*)(float, float, float, float, void *, int)>(&Lib_CRIMovieManager_init__0x3f7a9c));
