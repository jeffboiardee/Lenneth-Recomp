#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetVolumeBalance @ 0x5c931c

/* CSoundDriver_SetVolumeBalance(unsigned char, unsigned char) */

void CSoundDriver_SetVolumeBalance(void *self,uchar param_2,uchar param_3)

{
  ulong uVar1;
  uint uVar2;
  
  (void)param_3;
  uVar1 = (ulong)self;  // x0 is the CSoundDriver (Ghidra typed it as a byte)
  if (uVar1 == 0) {
    return;
  }
  uVar2 = ((uint)param_2 * 0x8000) / 0x7f;
  uVar2 = uVar2 + ((uint)param_2 * 0x8000 - uVar2 >> 1) >> 6;
  *(uint *)(uVar1 + 0x2fc) = uVar2;
  PspHsdAt3_updateVolume((PspHsdAt3 *)(uVar1 + 0x10),uVar2);
  return;
}


static lift_fn_register lift_reg_CSoundDriver_SetVolumeBalance(0x4c931cUL, (void *)static_cast<void (*)(void *, uchar, uchar)>(&CSoundDriver_SetVolumeBalance));
