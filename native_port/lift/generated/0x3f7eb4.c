#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_CRIMovieManager_isPreparingMovie @ 0x3f7eb4

uint Lib_CRIMovieManager_isPreparingMovie__0x3f7eb4(void)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3e80, 0, 8) & 1) == 0) &&
     (iVar3 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3e80, 0, 8)), puVar1 = (decltype(puVar1))lift_load(&PTR_singleton_00bc50c8, 0, 8),
     iVar3 != 0)) {
    *(undefined8 *)((*(unsigned char **)&PTR_singleton_00bc50c8) + 8) = 0;
    *(undefined8 *)puVar1 = 0;
    *(undefined8 *)(puVar1 + 0x18) = 0;
    *(undefined8 *)(puVar1 + 0x10) = 0;
    lift_cxa_atexit(lift_load(&PTR__Lib_CRIMovieManager_00bc3140, 0, 8),puVar1,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3e80, 0, 8));
  }
  uVar2 = (decltype(uVar2))fine_lib_Lib_CRIMovieManager_isPreparingMovie((Lib_CRIMovieManager *)lift_load(&PTR_singleton_00bc50c8, 0, 8));
  return uVar2 & 1;
}


static lift_fn_register lift_reg_Lib_CRIMovieManager_isPreparingMovie(0x2f7eb4UL, (void *)static_cast<uint (*)()>(&Lib_CRIMovieManager_isPreparingMovie__0x3f7eb4));
