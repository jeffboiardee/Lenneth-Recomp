#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawTilePS @ 0x4a99b0

/* LiteDraw_drawTilePS(unsigned int, float, float, float, float) */

void __thiscall
LiteDraw_drawTilePS(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,float param_5)

{
  LiteDraw_drawPoly4PS(self,param_1,param_2,param_3,param_2 + param_4,param_3,param_2,param_3 + param_5,
              param_2 + param_4,param_3 + param_5);
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawTilePS(0x3a99b0UL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float)>(&LiteDraw_drawTilePS));
