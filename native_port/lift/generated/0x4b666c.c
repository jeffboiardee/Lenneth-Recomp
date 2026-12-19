#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleFontManager @ 0x4b666c

/* TitleFontManager_TitleFontManager() */

void __thiscall TitleFontManager_TitleFontManager(TitleFontManager *self)

{
  *(undefined4 *)self = 0x133;
  memcpy(((unsigned char *)self) + 8,&DAT_00b86f48,0x1330);
  return;
}


static lift_fn_register lift_reg_TitleFontManager_TitleFontManager(0x3b666cUL, (void *)static_cast<void (*)(TitleFontManager *)>(&TitleFontManager_TitleFontManager));
