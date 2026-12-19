#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetCharacterName @ 0x421c3c

/* CVPDataBase_GetCharacterName(int) */

undefined8 __thiscall CVPDataBase_GetCharacterName(CVPDataBase *self,int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (1 < param_1) {
    iVar1 = param_1 + -1;
  }
  return *(undefined8 *)((*(unsigned char **)&PTR_g_pCharacterName_00bc2000) + (long)iVar1 * 8);
}


static lift_fn_register lift_reg_CVPDataBase_GetCharacterName(0x321c3cUL, (void *)static_cast<undefined8 (*)(CVPDataBase *, int)>(&CVPDataBase_GetCharacterName));
