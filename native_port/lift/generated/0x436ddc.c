#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// modeItem @ 0x436ddc

/* CMenuDLC_modeItem() */

void __thiscall CMenuDLC_modeItem(CMenuDLC *self)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  uint uVar5;
  ulong uVar6;
  ulong uVar7;
  bool bVar8;
  long lVar9;
  
  if (*(int *)(((unsigned char *)self) + 0x108) == 0) {
    uVar6 = 0;
    if (*(int *)(((unsigned char *)self) + 0x130) == 0) goto LAB_00436e30;
LAB_00436e58:
    lift_icall((void *)(**(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0));
    uVar7 = (decltype(uVar7))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x70));
    if ((uVar7 & 1) != 0) goto LAB_00436f0c;
    uVar6 = (ulong)((int)uVar6 + 1);
    if (*(int *)(((unsigned char *)self) + 0x158) != 0) goto LAB_00436e88;
LAB_00436e38:
    if (*(int *)(((unsigned char *)self) + 0x180) == 0) goto LAB_00436e40;
LAB_00436eb8:
    lift_icall((void *)(**(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0));
    uVar7 = (decltype(uVar7))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x70));
    if ((uVar7 & 1) != 0) goto LAB_00436f0c;
    uVar6 = (ulong)((int)uVar6 + 1);
    iVar1 = *(int *)(((unsigned char *)self) + 0x1a8);
  }
  else {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + 0xc0));
    uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0xc0) + 0x70));
    if ((uVar6 & 1) != 0) goto LAB_00436f0c;
    uVar6 = 1;
    if (*(int *)(((unsigned char *)self) + 0x130) != 0) goto LAB_00436e58;
LAB_00436e30:
    if (*(int *)(((unsigned char *)self) + 0x158) == 0) goto LAB_00436e38;
LAB_00436e88:
    lift_icall((void *)(**(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0));
    uVar7 = (decltype(uVar7))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x70));
    if ((uVar7 & 1) != 0) goto LAB_00436f0c;
    uVar6 = (ulong)((int)uVar6 + 1);
    if (*(int *)(((unsigned char *)self) + 0x180) != 0) goto LAB_00436eb8;
LAB_00436e40:
    iVar1 = *(int *)(((unsigned char *)self) + 0x1a8);
  }
  if (iVar1 != 0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + uVar6 * 8 + 0xc0));
    uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + uVar6 * 8 + 0xc0) + 0x70));
    if ((uVar6 & 1) != 0) {
LAB_00436f0c:
      CMenuManager_SoundPlay(0);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x250) = 0x1;
      return;
    }
  }
  uVar4 = (decltype(uVar4))lift_load(&DAT_009dde30, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009c93c8, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009c73e8, 0, 8);
  lVar9 = 0;
  bVar8 = false;
  do {
    uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsTrigger(*(StInfoSSAE **)(((unsigned char *)self) + lVar9 * 8 + 0x68));
    if ((uVar6 & 1) == 0) goto switchD_00436fb0_caseD_2;
    switch((int)lVar9) {
    case 1:
      bVar8 = true;
      break;
    case 3:
      CMenuManager_SoundPlay(2);
      *(undefined8 *)(((unsigned char *)self) + 0xe8) = uVar3;
      goto LAB_00436f74;
    case 4:
      CMenuManager_SoundPlay(2);
      *(undefined8 *)(((unsigned char *)self) + 0xe8) = uVar2;
      goto LAB_00436f74;
    case 5:
      CMenuManager_SoundPlay(2);
      *(undefined8 *)(((unsigned char *)self) + 0xe8) = uVar4;
LAB_00436f74:
      CMenuDLC_updateItemList(self);
      break;
    case 6:
      CMenuManager_SoundPlay(0);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x250) = 0x1;
    }
switchD_00436fb0_caseD_2:
    lVar9 = lVar9 + 1;
    if (lVar9 == 9) {
      uVar5 = (decltype(uVar5))CMenuManager_IsButtonCancel();
      if (bVar8 || (uVar5 & 1) != 0) {
        CMenuManager_SoundPlay(2);
        if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
          *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
      }
      if (((unsigned char *)self)[0x250] != (unsigned char)0x0) {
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
      }
      ScrollModule_update(*(ScrollModule **)(((unsigned char *)self) + 0xb8));
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuDLC_modeItem(0x336ddcUL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_modeItem));
