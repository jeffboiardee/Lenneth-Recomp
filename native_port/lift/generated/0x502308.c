#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MessageOut @ 0x502308

/* Camp_MessageOut(windowdata_tag*, unsigned char, int, unsigned char, int) */

int Camp_MessageOut(windowdata_tag *param_1,uchar param_2,int param_3,uchar param_4,int param_5)

{
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  long lVar5;
  uint uVar6;
  uint uVar7;
  ulong *puVar8;
  char *pcVar9;
  int iVar10;
  long lVar11;
  ulong uVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  bool bVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float local_c4;
  undefined1 *local_c0 [5];
  long local_98;
  
  lVar5 = tpidr_el0;
  local_98 = *(long *)(lVar5 + 0x28);
  drawMessage((float)((int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)((unsigned char *)param_1)[1] * 4) +
                      (int)*(short *)(((unsigned char *)param_1) + 0xc) + 0x10),
              (float)((int)*(short *)((long)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)((unsigned char *)param_1)[1] * 4) + 2) +
                      (int)*(short *)(((unsigned char *)param_1) + 0xe) + 0x10),16.0,*(int *)(((unsigned char *)param_1) + 4),
              (uchar)*param_1,(uchar)((unsigned char *)param_1)[1],*(int *)(((unsigned char *)param_1) + 8),param_2,param_3,param_4,
              param_5);
  puVar8 = (ulong *)xpGetSPADAddress();
  if (param_5 == 0) {
    uVar12 = (ulong)(byte)((unsigned char *)param_1)[1];
    iVar10 = (int)*(short *)(((unsigned char *)param_1) + 0xe);
  }
  else {
    iVar10 = 0;
    uVar12 = 0;
    *(undefined2 *)(((unsigned char *)param_1) + 0xe) = 0;
    ((unsigned char *)param_1)[1] = (unsigned char)0x0;
  }
  sVar3 = *(short *)(((unsigned char *)param_1) + 0xc);
  uVar7 = *(uint *)(((unsigned char *)param_1) + 4);
  sVar4 = *(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + uVar12 * 4);
  iVar10 = iVar10 + *(short *)((long)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + uVar12 * 4) + 2);
  MessageAccess_MessageAccess((MessageAccess *)local_c0);
  MessageAccess_setTable((MessageAccess *)local_c0,*(MessageTable **)lift_load(&PTR_pMessageHead_00bc1518, 0, 8));
  if (uVar7 == 0x11b) {
    pcVar9 = (char *)("Cannot raise level any further.");
  }
  else {
    if (uVar7 != 0x22c) {
      MessageAccess_setCurrentByMsgId((MessageAccess *)local_c0,uVar7);
      goto LAB_00502454;
    }
    pcVar9 = (char *)("Selected character is cursed.\nUnable to change equipment");
  }
  MessageAccess_setCurrentPtrTop((MessageAccess *)local_c0,(uchar *)pcVar9);
LAB_00502454:
  LIFT_DATA_PTR_BYTE(0xac1b28) = param_2;
  iVar14 = iVar10 + 2;
  *(undefined1 *)((long)puVar8 + 0xb) = 100;
  *puVar8 = *puVar8 | 3;
  if (param_3 == 0) {
    lVar11 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
    *(uint *)(puVar8 + 1) =
         *(byte *)(lVar11 + 0x170) + 0x40 | (uint)*(byte *)(lVar11 + 0x171) * 0x100 + 0x4000 |
         (uint)*(byte *)(lVar11 + 0x172) * 0x10000 + 0x400000 | 0x64000000;
  }
  else {
    *(uchar *)(puVar8 + 1) = param_4;
    *(uchar *)((long)puVar8 + 9) = param_4;
    *(undefined1 *)((long)puVar8 + 0xb) = 0x66;
    *(uchar *)((long)puVar8 + 10) = param_4;
  }
  fVar19 = 2.1474836e+09;
  if (*(short *)(((unsigned char *)param_1) + 0x12) != 0) {
    fVar19 = (float)(int)*(short *)(((unsigned char *)param_1) + 0x12);
  }
  local_c4 = 0.0;
  uVar7 = (decltype(uVar7))MessageAccess_getCh((MessageAccess *)local_c0);
  if (uVar7 == 0) {
    uVar15 = 0;
LAB_00502684:
    if (*(long *)(lVar5 + 0x28) != local_98) {
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail();
    }
    return (uVar15 & 0xffff | (iVar14 - iVar10) * 0x10000) + 0x100000;
  }
  iVar2 = (int)sVar3 + (int)sVar4;
  uVar13 = 0;
  uVar15 = 0;
  bVar17 = true;
  iVar16 = iVar2;
  fVar20 = fVar19;
  uVar6 = 0;
  if ((uVar7 & 0xff000000) == 0) goto LAB_00502594;
  do {
    uVar13 = uVar6;
    uVar7 = uVar7 & 0xffffff;
    if (uVar7 == 0x4001) {
      LIFT_DATA_PTR_BYTE(0xac1b28) = *local_c0[0];
      local_c0[0] = local_c0[0] + 1;
    }
    else {
      if (uVar7 != 0x4000) goto LAB_00502594;
      if (bVar17) {
        bVar17 = true;
        uVar13 = 0;
      }
      else {
        bVar17 = false;
        uVar13 = 0;
        iVar14 = iVar14 + 0x10;
        iVar16 = (int)*(short *)(((unsigned char *)param_1) + 0xc) +
                 (int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)((unsigned char *)param_1)[1] * 4);
        fVar20 = fVar19;
      }
    }
    while( true ) {
      uVar7 = (decltype(uVar7))MessageAccess_getCh((MessageAccess *)local_c0);
      if (uVar7 == 0) goto LAB_00502684;
      uVar6 = uVar13;
      if ((uVar7 & 0xff000000) != 0) break;
LAB_00502594:
      fVar18 = (float)MessageAccess_getChWidthF((MessageAccess *)local_c0,uVar7,1.0,1.0,12.0,uVar13,&local_c4);
      iVar1 = (int)fVar18 + (int)*(short *)(((unsigned char *)param_1) + 0x10) + 2;
      fVar18 = (float)iVar1;
      fVar20 = fVar20 - fVar18;
      bVar17 = fVar20 <= 0.0;
      if (bVar17) {
        iVar14 = iVar14 + 0x10;
        fVar20 = fVar19 - fVar18;
        iVar16 = (int)*(short *)(((unsigned char *)param_1) + 0xc) +
                 (int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)((unsigned char *)param_1)[1] * 4);
      }
      if (param_5 == 0) {
        GFontManager_addCharVpProg(local_c4 + (float)iVar16,(float)iVar14,14.0,uVar7);
      }
      iVar16 = iVar16 + iVar1;
      uVar13 = iVar16 - iVar2;
      if (iVar16 - iVar2 <= (int)uVar15) {
        uVar13 = uVar15;
      }
      uVar15 = uVar13;
      uVar13 = uVar7;
    }
  } while( true );
}


static lift_fn_register lift_reg_Camp_MessageOut(0x402308UL, (void *)static_cast<int (*)(windowdata_tag *, uchar, int, uchar, int)>(&Camp_MessageOut));
