#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x43d2f8

/* CMenuDLCTop_Action() */

void __thiscall CMenuDLCTop_Action(CMenuDLCTop *self)

{
  undefined *puVar1;
  int iVar2;
  ulong uVar3;
  long *plVar4;
  CommonDialog *pCVar5;
  CVPDataBase *this_00;
  CMenuDLCProp *this_01;
  undefined4 uVar6;
  CSSBPManager *this_02;
  
  uVar3 = (decltype(uVar3))CMenuBase_basicAction((CMenuBase *)self);
  if (((uVar3 & 1) == 0) || (((unsigned char *)self)[0x4c] == (unsigned char)0x0)) {
    return;
  }
  if (((unsigned char *)self)[0xa0] != (unsigned char)0x0) {
    *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0;
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    return;
  }
  if (*(long **)(((unsigned char *)self) + 0x98) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x98) + 0x18), *(long **)(((unsigned char *)self) + 0x98));
    plVar4 = (long *)(*(long **)(((unsigned char *)self) + 0x98));
    if ((1.0 <= *(float *)(plVar4 + 10)) && (2 < *(int *)((long)plVar4 + 0x5c))) {
      *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0x101;
      lift_icall((void *)(*plVar4 + 8));
      *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
    }
  }
  if (*(CommonDialog **)(((unsigned char *)self) + 0x90) == (CommonDialog *)0x0) {
    return;
  }
  iVar2 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0x90));
  if (iVar2 == 2) {
    pCVar5 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x90));
    uVar6 = 2;
  }
  else {
    if (iVar2 != 1) {
      if (iVar2 != 0) {
        uVar3 = (decltype(uVar3))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0x90));
        if ((uVar3 & 1) == 0) {
          return;
        }
        pCVar5 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x90));
        if (pCVar5 != (CommonDialog *)0x0) {
          CommonDialog_dtor(pCVar5);
          lift_delete(pCVar5);
        }
        *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
        puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
        this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (this_02 == (CSSBPManager *)0x0) {
          this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043d44c to 0043d44f has its CatchHandler @ 0043d510 */
          CSSBPManager_CSSBPManager(this_02);
          *(CSSBPManager **)puVar1 = this_02;
        }
        ((unsigned char *)this_02)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
        puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
        iVar2 = *(int *)(((unsigned char *)self) + 0xa8);
        if (iVar2 == 2) {
          this_01 = (CMenuDLCProp *)(lift_new(0x210));
                    /* try { // try from 0043d4d4 to 0043d4d7 has its CatchHandler @ 0043d50c */
          CMenuDLCProp_CMenuDLCProp(this_01);
          *(CMenuDLCProp **)(((unsigned char *)self) + 0x98) = this_01;
          *(undefined4 *)(((unsigned char *)this_01) + 0x54) = 0;
          if (*(float *)(((unsigned char *)this_01) + 0x50) == 1.0) {
            *(undefined4 *)(((unsigned char *)this_01) + 0x50) = 0x3f666666;
          }
          ((unsigned char *)this_01)[0x4c] = (unsigned char)0x1;
          *(undefined2 *)(((unsigned char *)self) + 0xa0) = 0;
          return;
        }
        if (iVar2 != 1) {
          if (iVar2 != 0) {
            return;
          }
          if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
            this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043d4ac to 0043d4af has its CatchHandler @ 0043d508 */
            CVPDataBase_CVPDataBase(this_00);
            *(CVPDataBase **)puVar1 = this_00;
          }
          CVPDataBase_LaunchBook();
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
        return;
      }
      pCVar5 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x90));
      *(undefined4 *)(((unsigned char *)self) + 0xa8) = 0;
      goto LAB_0043d3f4;
    }
    pCVar5 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x90));
    uVar6 = 1;
  }
  *(undefined4 *)(((unsigned char *)self) + 0xa8) = uVar6;
LAB_0043d3f4:
  CommonDialog_close(pCVar5,10);
  return;
}


static lift_fn_register lift_reg_CMenuDLCTop_Action(0x33d2f8UL, (void *)static_cast<void (*)(CMenuDLCTop *)>(&CMenuDLCTop_Action));
