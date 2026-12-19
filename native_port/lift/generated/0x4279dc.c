#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetTitleMovieMode @ 0x4279dc

/* CMenuManager_SetTitleMovieMode(bool) */

void __thiscall CMenuManager_SetTitleMovieMode(CMenuManager *self,bool param_1)

{
  long lVar1;
  
  lVar1 = *(long *)self;
  if (param_1) {
    if (lVar1 != 0) {
      *(undefined1 *)(lVar1 + 0x4e) = 0;
      return;
    }
  }
  else if (lVar1 != 0) {
    *(undefined1 *)(lVar1 + 0x4e) = 1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_SetTitleMovieMode(0x3279dcUL, (void *)static_cast<void (*)(CMenuManager *, bool)>(&CMenuManager_SetTitleMovieMode));
