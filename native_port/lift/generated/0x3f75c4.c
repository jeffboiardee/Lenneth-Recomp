#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// playMovie @ 0x3f75c4

/* fine_lib_Lib_CRIMovieManager_playMovie() */

void __thiscall fine_lib_Lib_CRIMovieManager_playMovie(Lib_CRIMovieManager *self)

{
  cricocos2d_mana_Player_start(*(Player **)(((unsigned char *)self) + 8));
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_playMovie(0x2f75c4UL, (void *)static_cast<void (*)(Lib_CRIMovieManager *)>(&fine_lib_Lib_CRIMovieManager_playMovie));
