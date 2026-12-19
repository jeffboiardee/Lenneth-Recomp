#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetAutoButtonAnime @ 0x3e7fcc

/* CSprSSBP_StInfoSSAE_SetAutoButtonAnime(int, bool) */

void __thiscall CSprSSBP_StInfoSSAE_SetAutoButtonAnime(StInfoSSAE *self,int param_1,bool param_2)

{
  *(int *)(((unsigned char *)self) + 0x20) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1c) = 0x1;
  ((unsigned char *)self)[0x28] = (unsigned char)param_2;
  CSprSSBP_StInfoSSAE_setAnimeInfo(self,param_1);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x0;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetAutoButtonAnime(0x2e7fccUL, (void *)static_cast<void (*)(StInfoSSAE *, int, bool)>(&CSprSSBP_StInfoSSAE_SetAutoButtonAnime));
