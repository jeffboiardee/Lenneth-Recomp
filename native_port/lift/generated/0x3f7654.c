#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isPreparingMovie @ 0x3f7654

/* fine_lib_Lib_CRIMovieManager_isPreparingMovie() */

bool __thiscall fine_lib_Lib_CRIMovieManager_isPreparingMovie(Lib_CRIMovieManager *self)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  if (*(Player **)(((unsigned char *)self) + 8) != (Player *)0x0) {
    iVar2 = cricocos2d_mana_Player_getStatus(*(Player **)(((unsigned char *)self) + 8));
    bVar1 = iVar2 - 1U < 3;
  }
  return bVar1;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_isPreparingMovie(0x2f7654UL, (void *)static_cast<bool (*)(Lib_CRIMovieManager *)>(&fine_lib_Lib_CRIMovieManager_isPreparingMovie));
