#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// prepareMovie @ 0x3f75bc

/* fine_lib_Lib_CRIMovieManager_prepareMovie() */

void __thiscall fine_lib_Lib_CRIMovieManager_prepareMovie(Lib_CRIMovieManager *self)

{
  cricocos2d_mana_Player_prepare(*(Player **)(((unsigned char *)self) + 8));
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_prepareMovie(0x2f75bcUL, (void *)static_cast<void (*)(Lib_CRIMovieManager *)>(&fine_lib_Lib_CRIMovieManager_prepareMovie));
