#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeTexture @ 0x4ad240

/* WindowManager_BUTTON_DATA_changeTexture(char const* const*) */

void __thiscall WindowManager_BUTTON_DATA_changeTexture(BUTTON_DATA *self,char **param_1)

{
  FSprite_changeTexture(*(FSprite **)(((unsigned char *)self) + 0x10),*param_1);
  FSprite_changeTexture(*(FSprite **)(((unsigned char *)self) + 0x18),param_1[1]);
  FSprite_changeTexture(*(FSprite **)(((unsigned char *)self) + 0x20),param_1[2]);
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_changeTexture(0x3ad240UL, (void *)static_cast<void (*)(BUTTON_DATA *, char **)>(&WindowManager_BUTTON_DATA_changeTexture));
