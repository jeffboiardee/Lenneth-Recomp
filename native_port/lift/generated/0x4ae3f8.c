#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateAlpha @ 0x4ae3f8

/* WindowManager_PARTS_DATA_updateAlpha(int) */

// NOTE: hand-fixed. updateAlpha(int) is a member of PARTS_DATA: x0 is the PARTS_DATA (its Sprite* at +0) and w1, the
// alpha, passes straight through to Sprite::setOpacity (+0x480). Ghidra typed `this` as the int and dropped the alpha.
void WindowManager_PARTS_DATA_updateAlpha(void *self, int alpha)

{
  long *sprite = *(long **)self;
  lift_icall((void *)(*sprite + 0x480), sprite, (unsigned long)(unsigned int)alpha);
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_updateAlpha(0x3ae3f8UL, (void *)static_cast<void (*)(void *, int)>(&WindowManager_PARTS_DATA_updateAlpha));
