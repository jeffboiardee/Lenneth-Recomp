#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isplayMovie @ 0x3f760c

/* fine_lib_Lib_CRIMovieManager_isplayMovie() */

bool __thiscall fine_lib_Lib_CRIMovieManager_isplayMovie(Lib_CRIMovieManager *self)

{
  bool bVar1;
  int iVar2;
  
  if ((*(Player **)(((unsigned char *)self) + 8) == (Player *)0x0) ||
     (iVar2 = cricocos2d_mana_Player_getStatus(*(Player **)(((unsigned char *)self) + 8)), iVar2 == 6)) {
    bVar1 = false;
  }
  else {
    iVar2 = cricocos2d_mana_Player_getStatus(*(Player **)(((unsigned char *)self) + 8));
    bVar1 = iVar2 != 0;
  }
  return bVar1;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_isplayMovie(0x2f760cUL, (void *)static_cast<bool (*)(Lib_CRIMovieManager *)>(&fine_lib_Lib_CRIMovieManager_isplayMovie));
