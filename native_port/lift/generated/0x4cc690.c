#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUnuse @ 0x4cc690

/* FontCharManager_CHAR_DATA_setUnuse() */

void __thiscall FontCharManager_CHAR_DATA_setUnuse(CHAR_DATA *self)

{
  FontCharManager_CHAR_DATA_setVisible(self,false);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xbb) = 0x0;
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setUnuse(0x3cc690UL, (void *)static_cast<void (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_setUnuse));
