#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlaySE @ 0x4fe820

/* PlaySE(unsigned int, short, unsigned short) */

undefined8 PlaySE(uint param_1,short param_2,ushort param_3)

{
  undefined *puVar1;
  ulong uVar2;
  undefined8 uVar3;
  CVPDataBase *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004fe85c to 004fe85f has its CatchHandler @ 004fe8d4 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar1 = self;
  }
  uVar2 = (decltype(uVar2))CVPDataBase_getIsMuteSe(self);
  if ((uVar2 & 1) == 0) {
    uVar3 = (decltype(uVar3))CSoundDriver_PlaySE(*(CSoundDriver **)lift_load(&PTR_pSound_00bc5c48, 0, 8),param_1,param_2,
                       param_3 & 0xff |
                       ((uint)(param_3 >> 8) * (uint)*(byte *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5ee)
                       >> 7) << 8);
    return uVar3;
  }
  return 0;
}


static lift_fn_register lift_reg_PlaySE(0x3fe820UL, (void *)static_cast<undefined8 (*)(uint, short, ushort)>(&PlaySE));
