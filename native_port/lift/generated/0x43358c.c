#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// shopMain @ 0x43358c

/* CMenuDLCProp_shopMain() */

undefined8 __thiscall CMenuDLCProp_shopMain(CMenuDLCProp *self)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  uint uVar5;
  ulong uVar6;
  bool bVar7;
  long lVar8;
  CVPDataBase *this_00;
  
  lVar8 = 0;
  bVar7 = false;
  do {
    if ((*(StInfoSSAE **)(((unsigned char *)self) + lVar8 * 8 + 0x70) == (StInfoSSAE *)0x0) ||
       (uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsTrigger(*(StInfoSSAE **)(((unsigned char *)self) + lVar8 * 8 + 0x70)),
       (uVar6 & 1) == 0)) goto switchD_0043361c_caseD_2;
    switch((int)lVar8) {
    case 1:
      bVar7 = true;
    default:
      goto switchD_0043361c_caseD_2;
    case 3:
      CMenuManager_SoundPlay(2);
      *(undefined4 *)(((unsigned char *)self) + 0xc0) = 3;
      *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 0;
      break;
    case 4:
      CMenuManager_SoundPlay(2);
      *(undefined4 *)(((unsigned char *)self) + 0xc0) = 1;
      *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 1;
      break;
    case 5:
      CMenuManager_SoundPlay(2);
      *(undefined4 *)(((unsigned char *)self) + 0xc0) = 2;
      *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 2;
      break;
    case 6:
      CMenuManager_SoundPlay(0);
      return 5000;
    }
    CMenuDLCProp_updateItemList(self);
switchD_0043361c_caseD_2:
    lVar8 = lVar8 + 1;
    if (lVar8 == 9) {
      uVar5 = (decltype(uVar5))CMenuManager_IsButtonCancel();
      if (bVar7 || (uVar5 & 1) != 0) {
        CMenuManager_SoundPlay(1);
        if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
          *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
      }
      puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      puVar3 = (decltype(puVar3))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
      lVar8 = 0;
      do {
        lift_icall((void *)(**(long **)(((unsigned char *)self) + lVar8 * 8 + 0x150) + 0x18), *(long **)(((unsigned char *)self) + lVar8 * 8 + 0x150));
        uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + lVar8 * 8 + 0x150) + 0x70));
        if (((uVar6 & 1) != 0) && (iVar2 = *(int *)(((unsigned char *)self) + lVar8 * 4 + 0x1a0), iVar2 != -1)) {
          this_00 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
          iVar1 = *(int *)(puVar3 + (long)iVar2 * 0x98);
          if (this_00 == (CVPDataBase *)0x0) {
            this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433710 to 00433713 has its CatchHandler @ 00433764 */
            CVPDataBase_CVPDataBase(this_00);
            *(CVPDataBase **)puVar4 = this_00;
          }
          uVar6 = (decltype(uVar6))CVPDataBase_IsDLCBuy(this_00,iVar1);
          if ((uVar6 & 1) == 0) {
            CMenuManager_SoundPlay(0);
            *(undefined **)(((unsigned char *)self) + 0x1d0) = puVar3 + (long)iVar2 * 0x98;
            return 2000;
          }
        }
        lVar8 = lVar8 + 1;
        if (lVar8 == 10) {
          ScrollModule_update(*(ScrollModule **)(((unsigned char *)self) + 0xd8));
          return 0;
        }
      } while( true );
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuDLCProp_shopMain(0x33358cUL, (void *)static_cast<undefined8 (*)(CMenuDLCProp *)>(&CMenuDLCProp_shopMain));
