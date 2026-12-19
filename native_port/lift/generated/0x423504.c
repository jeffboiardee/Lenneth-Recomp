#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsLockEnemyHit @ 0x423504

/* CVPDataBase_setIsLockEnemyHit(bool) */

void __thiscall CVPDataBase_setIsLockEnemyHit(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa5c] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsLockEnemyHit(0x323504UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsLockEnemyHit));
