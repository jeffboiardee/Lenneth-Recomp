#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeAnimLoadLogo @ 0x422bfc

/* CVPDataBase_changeAnimLoadLogo(int) */

void __thiscall CVPDataBase_changeAnimLoadLogo(CVPDataBase *self,int param_1)

{
  CSprSSBP_StInfoSSAE_ChangeAnime(lift_load_arg(&DAT_00c23d60),param_1,false);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_changeAnimLoadLogo(0x322bfcUL, (void *)static_cast<void (*)(CVPDataBase *, int)>(&CVPDataBase_changeAnimLoadLogo));
