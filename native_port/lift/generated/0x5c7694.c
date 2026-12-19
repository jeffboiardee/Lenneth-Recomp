#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateVolume @ 0x5c7694

/* PspHsdAt3_updateVolume(int) */

void __thiscall PspHsdAt3_updateVolume(PspHsdAt3 *self,int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  int iVar6;
  int iVar7;
  float fVar8;
  
  iVar7 = *(int *)self;
  fVar8 = (float)param_1;
  if (iVar7 != -1) {
    iVar6 = (int)((float)*(int *)(((unsigned char *)self) + 0xa0) * 3.0517578e-05 *
                 fVar8 * 3.0517578e-05 * (float)*(int *)(((unsigned char *)self) + 0x40));
    iVar3 = xpLibgte_rsin((*(int *)(((unsigned char *)self) + 0x44) * 0x3ff) / 0x7f);
    iVar3 = iVar3 * iVar6;
    iVar1 = iVar3 + 0xfff;
    if (-1 < iVar3) {
      iVar1 = iVar3;
    }
    iVar4 = xpLibgte_rcos((*(int *)(((unsigned char *)self) + 0x44) * 0x3ff) / 0x7f);
    iVar4 = iVar4 * iVar6;
    iVar3 = iVar4 + 0xfff;
    if (-1 < iVar4) {
      iVar3 = iVar4;
    }
    pspAt3SetVolume(iVar7,iVar3 >> 0xc,iVar1 >> 0xc);
  }
  iVar7 = *(int *)(((unsigned char *)self) + 0x68);
  if (iVar7 != -1) {
    iVar6 = (int)((float)*(int *)(((unsigned char *)self) + 0xa0) * 3.0517578e-05 *
                 fVar8 * 3.0517578e-05 * (float)*(int *)(((unsigned char *)self) + 0x60));
    iVar3 = xpLibgte_rsin((*(int *)(((unsigned char *)self) + 100) * 0x3ff) / 0x7f);
    iVar3 = iVar3 * iVar6;
    iVar1 = iVar3 + 0xfff;
    if (-1 < iVar3) {
      iVar1 = iVar3;
    }
    iVar4 = xpLibgte_rcos((*(int *)(((unsigned char *)self) + 100) * 0x3ff) / 0x7f);
    iVar4 = iVar4 * iVar6;
    iVar3 = iVar4 + 0xfff;
    if (-1 < iVar4) {
      iVar3 = iVar4;
    }
    pspAt3SetVolume(iVar7,iVar3 >> 0xc,iVar1 >> 0xc);
  }
  iVar7 = *(int *)(((unsigned char *)self) + 0xa0);
  lVar5 = 0;
  do {
    iVar3 = (*(int32_t *)&DAT_00d50730) *
            (int)(fVar8 * 3.0517578e-05 * (float)iVar7 * 3.0517578e-05 *
                 (float)*(int *)((long)&DAT_00d50700 + lVar5));
    iVar1 = iVar3 + 0x7fff;
    if (-1 < iVar3) {
      iVar1 = iVar3;
    }
    if ((CSoundDriver *)lift_load(&DAT_00d50890, 0, 8) != (CSoundDriver *)0x0) {
      uVar2 = *(uint *)((long)&DAT_00d506e8 + lVar5);
      if ((uVar2 != 0) && (*(int *)(lift_load(&DAT_00d50890, 0, 8) + (ulong)uVar2 * 0x48 + 0xf4) != -1)) {
        CSoundDriver_setSeVolumePan(lift_load_arg(&DAT_00d50890),uVar2,iVar1 >> 0xf & 0xff,(uint)(byte)(&DAT_00d50718)[lVar5]);
      }
    }
    lVar5 = lVar5 + 4;
  } while (lVar5 != 0x18);
  return;
}


static lift_fn_register lift_reg_PspHsdAt3_updateVolume(0x4c7694UL, (void *)static_cast<void (*)(PspHsdAt3 *, int)>(&PspHsdAt3_updateVolume));
