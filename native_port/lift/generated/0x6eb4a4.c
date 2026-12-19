#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ActionBufferInit @ 0x6eb4a4

/* Title_ActionBufferInit() */

extern "C" void Title_ActionBufferInit(void)

{
  undefined8 *puVar1;
  long lVar2;
  
  lVar2 = 0x90;
  puVar1 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_pActionHead_00bc1d20, 0, 8));
  do {
    *puVar1 = (undefined8)(0);
    puVar1[0x28] = (undefined8)(0);
    lVar2 = lVar2 + -2;
    puVar1 = (undefined8 *)(puVar1 + 0x50);
  } while (lVar2 != 0);
  return;
}


static lift_fn_register lift_reg_Title_ActionBufferInit(0x5eb4a4UL, (void *)static_cast<void (*)()>(&Title_ActionBufferInit));
