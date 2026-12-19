#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsVoiceCollectionRate100 @ 0x4252c0

/* CVPDataBase_IsVoiceCollectionRate100() */

byte CVPDataBase_IsVoiceCollectionRate100(void)

{
  long lVar1;
  ulong uVar2;
  undefined *puVar3;
  undefined *puVar4;
  CVPDataBase *self;
  StSaveData *pSVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  ulong uVar9;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_usVoiceSerialNumber_00bc1170, 0, 8);
  if (*(short *)lift_load(&PTR_usVoiceSerialNumber_00bc1170, 0, 8) != 0) {
    pSVar5 = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
    uVar7 = 0;
    uVar9 = 0;
    uVar6 = 0;
    do {
      if (pSVar5 == (StSaveData *)0x0) {
        pSVar5 = (StSaveData *)(lift_new(0x594));
        CVPSystemData_StSaveData_StSaveData(pSVar5);
        *(StSaveData **)puVar4 = pSVar5;
      }
      uVar2 = uVar9 >> 3;
      lVar1 = uVar9 * 2;
      uVar8 = (uint)uVar9;
      uVar9 = uVar9 + 1;
      if ((1 << (ulong)(uVar8 & 7) & (uint)(byte)((unsigned char *)pSVar5)[(uVar2 & 0x1fffffff) + 0x38]) != 0) {
        uVar6 = uVar6 + 1;
      }
      uVar7 = uVar7 + 0x5f;
    } while (*(short *)(puVar3 + lVar1 + 2) != 0);
    if (uVar7 / 100 < uVar6) {
      return 1;
    }
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004253b8 to 004253bb has its CatchHandler @ 004253e0 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar3 = self;
    pSVar5 = (StSaveData *)(*(StSaveData **)puVar4);
  }
  else {
    pSVar5 = (StSaveData *)(*(StSaveData **)puVar4);
  }
  if (pSVar5 == (StSaveData *)0x0) {
    pSVar5 = (StSaveData *)(lift_new(0x594));
    CVPSystemData_StSaveData_StSaveData(pSVar5);
    *(StSaveData **)puVar4 = pSVar5;
  }
  return (byte)((unsigned char *)pSVar5)[0x20] >> 6 & 1;
}


static lift_fn_register lift_reg_CVPDataBase_IsVoiceCollectionRate100(0x3252c0UL, (void *)static_cast<byte (*)()>(&CVPDataBase_IsVoiceCollectionRate100));
