#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SearchActionBuffer @ 0x50e7e4

/* Camp_SearchActionBuffer(void (*)(ACTIONDATA*)) */

undefined8 * Camp_SearchActionBuffer(_func_void_ACTIONDATA_ptr *param_1)

{
  undefined8 *puVar1;
  int iVar2;
  
  puVar1 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_pActionHead_00bc1d20, 0, 8));
  if (puVar1 != (undefined8 *)0x0) {
    iVar2 = 0x60;
    do {
      if ((_func_void_ACTIONDATA_ptr *)*puVar1 == param_1) {
        return puVar1;
      }
      iVar2 = iVar2 + -1;
      puVar1 = (undefined8 *)(puVar1 + 0x28);
    } while (iVar2 != 0);
  }
  return (undefined8 *)0x0;
}


static lift_fn_register lift_reg_Camp_SearchActionBuffer(0x40e7e4UL, (void *)static_cast<undefined8 * (*)(_func_void_ACTIONDATA_ptr *)>(&Camp_SearchActionBuffer));
