#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x43689c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuDLC_Action() */

void __thiscall CMenuDLC_Action(CMenuDLC *self)

{
  CMenuDLC *pCVar1;
  StItemInfo *pSVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  byte bVar8;
  ulong uVar9;
  long *plVar10;
  CDLCBoard *this_00;
  CMenuDLCProp *this_01;
  CVPDataBase *this_02;
  long lVar11;
  int iVar12;
  CMenuDLC *pCVar13;
  long lVar14;
  
  uVar9 = (decltype(uVar9))CMenuBase_basicAction((CMenuBase *)self);
  if ((((uVar9 & 1) != 0) && (*(float *)(((unsigned char *)self) + 0x50) <= 0.0)) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) {
    CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
  }
  if ((((unsigned char *)self)[0x250] == (unsigned char)0x0) && (((unsigned char *)self)[0x251] == (unsigned char)0x0)) {
    CMenuDLC_modeItem(self);
    return;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x68) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x68) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x70) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x70) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x78) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x78) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x80) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x80) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x88) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x90) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x90) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x98) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x98) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 6) = 0;
  }
  if (*(char *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 6) = 0;
  }
  this_01 = (CMenuDLCProp *)(*(CMenuDLCProp **)(((unsigned char *)self) + 600));
  if (this_01 == (CMenuDLCProp *)0x0) {
    if ((*(float *)(((unsigned char *)self) + 0x260) < 1.0) && (((unsigned char *)self)[0x251] == (unsigned char)0x0)) {
      return;
    }
    CMenuDLC_SetCheatEnableUpdate(self);
    this_01 = (CMenuDLCProp *)(lift_new(0x210));
                    /* try { // try from 004369c4 to 004369c7 has its CatchHandler @ 00436d00 */
    CMenuDLCProp_CMenuDLCProp(this_01);
    *(CMenuDLCProp **)(((unsigned char *)self) + 600) = this_01;
    *(undefined4 *)(((unsigned char *)this_01) + 0x54) = 0;
    if (*(float *)(((unsigned char *)this_01) + 0x50) == 1.0) {
      *(undefined4 *)(((unsigned char *)this_01) + 0x50) = 0x3f666666;
    }
    ((unsigned char *)this_01)[0x4c] = (unsigned char)0x1;
  }
  lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x18), this_01);
  plVar10 = (long *)(*(long **)(((unsigned char *)self) + 600));
  if (((plVar10 != (long *)0x0) && (1.0 <= *(float *)(plVar10 + 10))) &&
     (2 < *(int *)((long)plVar10 + 0x5c))) {
    *(undefined2 *)(((unsigned char *)self) + 0x250) = 0;
    lift_icall((void *)(*plVar10 + 8));
    *(undefined8 *)(((unsigned char *)self) + 600) = 0;
    CMenuDLC_getItemInfo(self);
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x68) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x68) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x70) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x70) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x78) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x78) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x80) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x80) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x88) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x90) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x90) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0x98) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x98) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 6) = 1;
    }
    if (*(char *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) != '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 6) = 1;
    }
    CMenuDLC_updateItemList(self);
    uVar7 = (decltype(uVar7))lift_load(&_UNK_009dd348, 0, 8);
    uVar6 = (decltype(uVar6))lift_load(&_DAT_009dd340, 0, 8);
    if (((*(int *)(((unsigned char *)self) + 0x108) != 0) || (*(int *)(((unsigned char *)self) + 0x130) != 0)) ||
       ((*(int *)(((unsigned char *)self) + 0x158) != 0 ||
        ((*(int *)(((unsigned char *)self) + 0x180) != 0 || (*(int *)(((unsigned char *)self) + 0x1a8) != 0)))))) {
      iVar4 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPosTbl_00bc40b0) + 0x5d8);
      iVar5 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPosTbl_00bc40b0) + 0x5dc);
      lVar11 = 0;
      iVar12 = 0;
      pCVar1 = (CMenuDLC *)(((unsigned char *)self) + 0xc0);
      pSVar2 = (StItemInfo *)(((unsigned char *)self) + 0xf0);
      puVar3 = (*(unsigned char **)&PTR_vtable_00bc15a8) + 0x10;
      plVar10 = (long *)(*(long **)pCVar1);
      while( true ) {
        if (plVar10 != (long *)0x0) {
          lift_icall((void *)(*plVar10 + 8));
        }
        *(undefined8 *)(((unsigned char *)pCVar1) + lVar11 * 8) = 0;
        if (*(int *)(((unsigned char *)pSVar2) + 0x18) != 0) {
          this_00 = (CDLCBoard *)(lift_new(0x90));
          *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f800000;
          *(undefined2 *)(((unsigned char *)this_00) + 0x4c) = 0;
          ((unsigned char *)this_00)[0x4e] = (unsigned char)0x1;
          *(undefined8 *)(((unsigned char *)this_00) + 0x5c) = uVar7;
          *(undefined8 *)(((unsigned char *)this_00) + 0x54) = uVar6;
          *(undefined4 *)(((unsigned char *)this_00) + 100) = 0;
          *(undefined **)this_00 = puVar3;
          *(int *)(((unsigned char *)this_00) + 0x80) = iVar12;
          ((unsigned char *)this_00)[0x84] = (unsigned char)0x0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x88) = 0;
          pCVar13 = (CMenuDLC *)(((unsigned char *)self) + (long)iVar12 * 8 + 0xc0);
          *(CDLCBoard **)pCVar13 = this_00;
          CDLCBoard_Init(this_00,*(void **)(((unsigned char *)self) + 0xb8),iVar4,iVar5 + iVar12 * 0xbd,
                          *(int *)(((unsigned char *)self) + 0x60));
          lVar14 = *(long *)pCVar13;
          this_02 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
          if (this_02 == (CVPDataBase *)0x0) {
            this_02 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00436c44 to 00436c47 has its CatchHandler @ 00436d0c */
            CVPDataBase_CVPDataBase(this_02);
            *(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) = this_02;
          }
          bVar8 = CVPDataBase_IsCheatEnable(this_02,(&DAT_009dded0)[lVar11]);
          *(byte *)(lVar14 + 0x84) = bVar8 & 1;
          CDLCBoard_AdjustItemInfo(*(CDLCBoard **)pCVar13,pSVar2,*(void **)(((unsigned char *)self) + 0xb8));
          iVar12 = iVar12 + 1;
        }
        lVar11 = lVar11 + 1;
        pSVar2 = (StItemInfo *)(((unsigned char *)pSVar2) + 0x28);
        if (lVar11 == 5) break;
        plVar10 = (long *)(*(long **)(((unsigned char *)pCVar1) + lVar11 * 8));
      }
      CMenuDLC_getItemInfo(self);
      CMenuDLC_updateItemList(self);
      return;
    }
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
    *(undefined4 *)(((unsigned char *)self) + 0x5c) = 3;
  }
  return;
}


static lift_fn_register lift_reg_CMenuDLC_Action(0x33689cUL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_Action));
