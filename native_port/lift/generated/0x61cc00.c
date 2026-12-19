#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MainWindowOut @ 0x61cc00

/* MainWindowOut(unsigned long*, PS1_RECT const*, bool, int, PS1_RECT const*) */

undefined8
MainWindowOut(ulong *param_1,PS1_RECT *param_2,bool param_3,int param_4,PS1_RECT *param_5)

{
  short sVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  uchar uVar8;
  uchar uVar9;
  uchar uVar10;
  byte bVar11;
  long lVar12;
  byte bVar13;
  byte bVar14;
  
  GWindowManager_setWindowGroup(0);
  GWindowManager_setWindowType(0);
  lVar12 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  bVar14 = *(byte *)(lVar12 + 0x170);
  bVar13 = *(byte *)(lVar12 + 0x171);
  bVar11 = *(byte *)(lVar12 + 0x172);
  if (!param_3) {
    bVar14 = bVar14 >> 1;
    bVar13 = bVar13 >> 1;
    bVar11 = bVar11 >> 1;
  }
  sVar4 = *(short *)param_2;
  iVar2 = (int)*(short *)(((unsigned char *)param_2) + 4) + (int)sVar4;
  if (-1 < iVar2) {
    sVar5 = *(short *)(((unsigned char *)param_2) + 2);
    iVar3 = (int)*(short *)(((unsigned char *)param_2) + 6) + (int)sVar5;
    if (-1 < iVar3) {
      if (param_4 == 0) {
        GWindowManager_drawRect((int)sVar4,(int)sVar5,(int)*(short *)(((unsigned char *)param_2) + 4),(int)*(short *)(((unsigned char *)param_2) + 6),
                   0xff,false);
        return 1;
      }
      uVar8 = bVar14 + 0x40;
      sVar4 = sVar4 + 2;
      sVar5 = sVar5 + 2;
      uVar9 = bVar13 + 0x40;
      sVar1 = (short)((uint)(iVar2 * 0x10000 + -0x20000) >> 0x10);
      sVar7 = sVar1 - sVar4;
      uVar10 = bVar11 + 0x40;
      Draw_TexWindow(param_1,sVar4,sVar5,sVar7,*(short *)(((unsigned char *)param_5) + 2),uVar8,uVar9,uVar10);
      Draw_TexWindow(param_1,sVar4,*(short *)(((unsigned char *)param_5) + 2) + sVar5,*(short *)param_5,
                     *(short *)(((unsigned char *)param_5) + 6),uVar8,uVar9,uVar10);
      Draw_TexWindow(param_1,sVar1 - *(short *)param_5,*(short *)(((unsigned char *)param_5) + 2) + sVar5,
                     *(short *)param_5,*(short *)(((unsigned char *)param_5) + 6),uVar8,uVar9,uVar10);
      sVar1 = *(short *)(((unsigned char *)param_5) + 2) + sVar5 + *(short *)(((unsigned char *)param_5) + 6);
      sVar6 = (short)((uint)(iVar3 * 0x10000 + -0x20000) >> 0x10);
      Draw_TexWindow(param_1,sVar4,sVar1,sVar7,sVar6 - sVar1,uVar8,uVar9,uVar10);
      Draw_TexWindow(param_1 + -2,sVar4,sVar5,sVar7,sVar6 - sVar5,uVar8,uVar9,uVar10);
    }
  }
  return 0;
}


static lift_fn_register lift_reg_MainWindowOut(0x51cc00UL, (void *)static_cast<undefined8 (*)(ulong *, PS1_RECT *, bool, int, PS1_RECT *)>(&MainWindowOut));
