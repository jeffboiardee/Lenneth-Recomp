#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFontBaseW @ 0x4cdebc

/* FontCharManager_getFontBaseW(FontCharManager::FONT_TYPE) */

float FontCharManager_getFontBaseW(uint param_1)

{
  ushort uVar1;
  long lVar2;
  
  lVar2 = FontCharResource_getChFontTableInfo(param_1);
  uVar1 = *(ushort *)(lVar2 + 0x10);
  if (uVar1 == 0) {
    uVar1 = *(ushort *)(lVar2 + 0xc);
  }
  return (float)uVar1;
}


static lift_fn_register lift_reg_FontCharManager_getFontBaseW(0x3cdebcUL, (void *)static_cast<float (*)(uint)>(&FontCharManager_getFontBaseW));
