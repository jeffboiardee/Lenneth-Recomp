#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEdgeColor @ 0x4ccfb8

/* FontCharManager_CHAR_DATA_setEdgeColor(unsigned int) */

void __thiscall FontCharManager_CHAR_DATA_setEdgeColor(CHAR_DATA *self,uint param_1)

{
  FontCharManager_CHAR_DATA_setEdge(self,*(float *)(((unsigned char *)self) + 0x94),param_1,false);
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setEdgeColor(0x3ccfb8UL, (void *)static_cast<void (*)(CHAR_DATA *, uint)>(&FontCharManager_CHAR_DATA_setEdgeColor));
