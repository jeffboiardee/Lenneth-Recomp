#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// scrollBarShowCheck @ 0x4b4ff8

/* ScrollModule_scrollBarShowCheck() */

bool __thiscall ScrollModule_scrollBarShowCheck(ScrollModule *self)

{
  if (*(long *)(((unsigned char *)self) + 0xa0) == 0) {
    return 0.0 < *(float *)(((unsigned char *)self) + 0xe0);
  }
  return 0 < *(int *)(*(long *)(((unsigned char *)self) + 0xa0) + 0x38);
}


static lift_fn_register lift_reg_ScrollModule_scrollBarShowCheck(0x3b4ff8UL, (void *)static_cast<bool (*)(ScrollModule *)>(&ScrollModule_scrollBarShowCheck));
