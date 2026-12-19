#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// searchCharDataEx @ 0x4cda50

/* FontCharManager_searchCharDataEx(CHAR_DATA*) */

CHAR_DATA * __thiscall FontCharManager_searchCharDataEx(FontCharManager *self,CHAR_DATA *param_1)

{
  long *plVar1;
  CHAR_DATA *pCVar2;
  
  plVar1 = (long *)(*(long **)self);
  do {
    if (plVar1 == *(long **)(((unsigned char *)self) + 8)) {
      return (CHAR_DATA *)0x0;
    }
    pCVar2 = (CHAR_DATA *)*plVar1;
    plVar1 = (long *)(plVar1 + 1);
  } while (pCVar2 != param_1);
  return pCVar2;
}


static lift_fn_register lift_reg_FontCharManager_searchCharDataEx(0x3cda50UL, (void *)static_cast<CHAR_DATA * (*)(FontCharManager *, CHAR_DATA *)>(&FontCharManager_searchCharDataEx));
