#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFontBaseW @ 0x4cd85c

/* FontCharManager_CHAR_DATA_getFontBaseW() const */

float __thiscall FontCharManager_CHAR_DATA_getFontBaseW(CHAR_DATA *self)

{
  ushort uVar1;
  long lVar2;
  
  lVar2 = FontCharResource_getChFontTableInfo(*(uint *)(((unsigned char *)self) + 0xb4));
  uVar1 = *(ushort *)(lVar2 + 0x10);
  if (uVar1 == 0) {
    uVar1 = *(ushort *)(lVar2 + 0xc);
  }
  return (float)uVar1;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_getFontBaseW(0x3cd85cUL, (void *)static_cast<float (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_getFontBaseW));
