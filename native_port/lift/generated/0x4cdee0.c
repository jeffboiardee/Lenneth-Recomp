#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFontBaseH @ 0x4cdee0

/* FontCharManager_getFontBaseH(FontCharManager::FONT_TYPE) */

float FontCharManager_getFontBaseH(uint param_1)

{
  ushort uVar1;
  long lVar2;
  
  lVar2 = FontCharResource_getChFontTableInfo(param_1);
  uVar1 = *(ushort *)(lVar2 + 0x12);
  if (uVar1 == 0) {
    uVar1 = *(ushort *)(lVar2 + 0xe);
  }
  return (float)uVar1;
}


static lift_fn_register lift_reg_FontCharManager_getFontBaseH(0x3cdee0UL, (void *)static_cast<float (*)(uint)>(&FontCharManager_getFontBaseH));
