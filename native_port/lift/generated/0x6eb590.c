#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SearchActionBuffer @ 0x6eb590

/* Title_SearchActionBuffer(void (*)(ACTIONDATA*)) */

undefined8 * Title_SearchActionBuffer(_func_void_ACTIONDATA_ptr *param_1)

{
  undefined8 *puVar1;
  int iVar2;
  
  puVar1 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_pActionHead_00bc1d20, 0, 8));
  iVar2 = 0x90;
  do {
    if ((_func_void_ACTIONDATA_ptr *)*puVar1 == param_1) {
      return puVar1;
    }
    iVar2 = iVar2 + -1;
    puVar1 = (undefined8 *)(puVar1 + 0x28);
  } while (iVar2 != 0);
  return (undefined8 *)0x0;
}


static lift_fn_register lift_reg_Title_SearchActionBuffer(0x5eb590UL, (void *)static_cast<undefined8 * (*)(_func_void_ACTIONDATA_ptr *)>(&Title_SearchActionBuffer));
