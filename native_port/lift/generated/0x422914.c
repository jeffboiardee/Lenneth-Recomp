#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeCommonBackScreenAlpha @ 0x422914

/* CVPDataBase_changeCommonBackScreenAlpha(float) */

void CVPDataBase_changeCommonBackScreenAlpha(float param_1)

{
  if ((FSprite *)lift_load(&DAT_00c23d58, 0, 8) == (FSprite *)0x0) {
    return;
  }
  // NOTE: hand-fixed: setOpacity(sprite, (int)(param_1 * 255)) (0x322930..0x322944); Ghidra dropped the receiver.
  FSprite_setOpacity(lift_load_arg(&DAT_00c23d58),(uchar)(int)(param_1 * 255.0f));
  FSprite_setVisible(lift_load_arg(&DAT_00c23d58),0.0 < param_1);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_changeCommonBackScreenAlpha(0x322914UL, (void *)static_cast<void (*)(float)>(&CVPDataBase_changeCommonBackScreenAlpha));
