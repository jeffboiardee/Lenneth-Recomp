#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CHAR_DATA @ 0x4cbd4c

/* FontCharManager_CHAR_DATA_dtor() */

void __thiscall FontCharManager_CHAR_DATA_dtor(CHAR_DATA *self)

{
                    /* try { // try from 004cbd5c to 004cbd8b has its CatchHandler @ 004cbd98 */
  FontCharManager_CHAR_DATA_releaseEdge(self);
  if (*(long *)(((unsigned char *)self) + 0x18) != 0) {
    forceDeleteCocosNode_Sprite((Sprite **)(((unsigned char *)self) + 0x18));
    *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x9c) = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xb9) = 0x0;
  }
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    forceDeleteCocosNode_Sprite((Sprite **)(((unsigned char *)self) + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_dtor(0x3cbd4cUL, (void *)static_cast<void (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_dtor));
