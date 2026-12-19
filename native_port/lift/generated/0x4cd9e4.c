#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FontCharManager @ 0x4cd9e4

/* FontCharManager_FontCharManager() */

void __thiscall FontCharManager_FontCharManager(FontCharManager *self)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_009e8b90, 0, 8);
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = uVar1;
                    /* try { // try from 004cda08 to 004cda0b has its CatchHandler @ 004cda18 */
  FontCharResource_create();
  return;
}


static lift_fn_register lift_reg_FontCharManager_FontCharManager(0x3cd9e4UL, (void *)static_cast<void (*)(FontCharManager *)>(&FontCharManager_FontCharManager));
