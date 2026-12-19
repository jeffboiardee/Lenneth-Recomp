#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FieldMove @ 0x6ed090

/* Title_FieldMove(ACTIONDATA*) */

void Title_FieldMove(ACTIONDATA *param_1)

{
  int iVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  int iVar5;
  undefined *puVar6;
  undefined4 uVar7;
  ulong uVar8;
  void **ppvVar9;
  uint uVar10;
  unsigned char AVar11;
  long lVar12;
  
  AVar11 = ((unsigned char *)param_1)[8];
  if (AVar11 == (unsigned char)0x2) {
    uVar8 = (decltype(uVar8))CCD_IsRead();
    if (((uVar8 & 1) == 0) && ((char)(*(unsigned char **)&PTR_AllFlag1_00bc2158)[1] < '\0')) {
      *(undefined8 *)param_1 = 0;
      Title_FieldLoad(*(int *)(((unsigned char *)param_1) + 0x10));
      return;
    }
  }
  else {
    if (AVar11 == (unsigned char)0x1) {
      uVar8 = (decltype(uVar8))CCD_IsRead();
      if ((uVar8 & 1) != 0) {
        return;
      }
      ppvVar9 = *(void ***)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
      if ((long)*(short *)((long)ppvVar9 + 0x504) == 0x800) {
        uVar10 = 0x12bd;
      }
      else {
        uVar10 = (uint)*(ushort *)
                        ((*(unsigned char **)&PTR_MapTable_00bc4bc0) + (long)*(short *)((long)ppvVar9 + 0x504) * 10);
      }
      *(short *)((long)ppvVar9 + 0x4fe) = (short)uVar10;
      CCD_OpenReadMalloc(ppvVar9,uVar10);
      AVar11 = (unsigned char)0x2;
    }
    else {
      if (AVar11 != (unsigned char)0x0) {
        return;
      }
      uVar8 = (decltype(uVar8))CCD_IsRead();
      puVar6 = (decltype(puVar6))lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
      if ((uVar8 & 1) != 0) {
        return;
      }
      lVar12 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
      *(void **)(lVar12 + 0x58) = (void *)0x0;
      *(undefined2 *)(lVar12 + 0x500) = 0;
      if ((long)*(short *)(lVar12 + 0x504) != 0x800) {
        sVar3 = *(short *)((*(unsigned char **)&PTR_MapTable_00bc4bc0) + (long)*(short *)(lVar12 + 0x504) * 10);
        uVar4 = *(ushort *)
                 ((long)((*(unsigned char **)&PTR_MapTable_00bc4bc0) + (long)*(short *)(lVar12 + 0x504) * 10) + 8);
        iVar1 = sVar3 + -0x1278;
        iVar5 = sVar3 + -0xe14;
        if (iVar5 < 0) {
          iVar5 = 0xe14 - sVar3;
        }
        if (iVar1 < 0) {
          iVar1 = 0x1278 - sVar3;
        }
        uVar2 = uVar4 + 0x464;
        if (iVar5 <= iVar1) {
          uVar2 = uVar4;
        }
        *(ushort *)(lVar12 + 0x500) = uVar2;
        uVar7 = (decltype(uVar7))CCD_OpenReadMalloc((void **)(lVar12 + 0x58),(uint)uVar2);
        *(undefined4 *)(*(long *)puVar6 + 0x60) = uVar7;
      }
      AVar11 = (unsigned char)0x1;
    }
    ((unsigned char *)param_1)[8] = AVar11;
  }
  return;
}


static lift_fn_register lift_reg_Title_FieldMove(0x5ed090UL, (void *)static_cast<void (*)(ACTIONDATA *)>(&Title_FieldMove));
