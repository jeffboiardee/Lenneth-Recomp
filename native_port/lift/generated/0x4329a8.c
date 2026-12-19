#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x4329a8

/* CMenuDLCProp_Action() */

void __thiscall CMenuDLCProp_Action(CMenuDLCProp *self)

{
  undefined *puVar1;
  int iVar2;
  long *plVar3;
  ulong uVar4;
  undefined4 uVar5;
  CSSBPManager *pCVar6;
  
  if (((unsigned char *)self)[0x208] != (unsigned char)0x0) {
    if (*(long **)(((unsigned char *)self) + 0x68) == (long *)0x0) {
      return;
    }
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x68) + 0x18), *(long **)(((unsigned char *)self) + 0x68));
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x68));
    if (*(float *)(plVar3 + 10) < 1.0) {
      return;
    }
    if (*(int *)((long)plVar3 + 0x5c) < 3) {
      return;
    }
    lift_icall((void *)(*plVar3 + 8));
    *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x208) = 0x0;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x150) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x158) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x160) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x168) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x170) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x178) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x180) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x188) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 400) + 0x68) = 1;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x198) + 0x68) = 1;
    puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (pCVar6 == (CSSBPManager *)0x0) {
      pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00432a7c to 00432a7f has its CatchHandler @ 00432bf8 */
      CSSBPManager_CSSBPManager(pCVar6);
      *(CSSBPManager **)puVar1 = pCVar6;
    }
    ((unsigned char *)pCVar6)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
    CMenuDLCProp_updateItemList(self);
    return;
  }
  uVar4 = (decltype(uVar4))CMenuBase_basicAction((CMenuBase *)self);
  if ((((uVar4 & 1) != 0) && (*(float *)(((unsigned char *)self) + 0x50) <= 0.0)) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) {
    CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
  }
  iVar2 = *(int *)(((unsigned char *)self) + 0x1fc);
  if (iVar2 < 2000) {
    if (iVar2 != 0) {
      if (iVar2 != 1000) {
        return;
      }
      iVar2 = CMenuDLCProp_shopMain(self);
      uVar5 = 5000;
      if (iVar2 != 5000) {
        if (iVar2 != 2000) {
          return;
        }
        *(undefined4 *)(((unsigned char *)self) + 0x1fc) = 2000;
        puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
        pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (pCVar6 == (CSSBPManager *)0x0) {
          pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00432b74 to 00432b77 has its CatchHandler @ 00432bf4 */
          CSSBPManager_CSSBPManager(pCVar6);
          *(CSSBPManager **)puVar1 = pCVar6;
        }
        ((unsigned char *)pCVar6)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
        return;
      }
      goto LAB_00432be0;
    }
    uVar4 = (decltype(uVar4))CMenuDLCProp_shopInit(self);
joined_r0x00432bd8:
    if ((uVar4 & 1) == 0) {
      return;
    }
  }
  else {
    if (iVar2 != 2000) {
      if (iVar2 == 5000) {
        *(undefined4 *)(((unsigned char *)self) + 0x1fc) = 0x13ec;
        *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 0;
        return;
      }
      if (iVar2 != 0x13ec) {
        return;
      }
      uVar4 = (decltype(uVar4))CMenuDLCProp_recoveryMode(self);
      goto joined_r0x00432bd8;
    }
    uVar4 = (decltype(uVar4))CMenuDLCProp_shoppingMode(self);
    if ((uVar4 & 1) == 0) {
      return;
    }
    CMenuDLCProp_updateItemList(self);
  }
  uVar5 = 1000;
LAB_00432be0:
  *(undefined4 *)(((unsigned char *)self) + 0x1fc) = uVar5;
  return;
}


static lift_fn_register lift_reg_CMenuDLCProp_Action(0x3329a8UL, (void *)static_cast<void (*)(CMenuDLCProp *)>(&CMenuDLCProp_Action));
