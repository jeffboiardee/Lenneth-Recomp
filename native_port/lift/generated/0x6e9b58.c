#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DemoCheck @ 0x6e9b58

/* Title_DemoCheck() */

extern "C" void Title_DemoCheck(void)

{
  ushort uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  long lVar7;
  undefined8 *puVar8;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_DemoCount_00bc44f8, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  if (((((byte)*(unsigned char *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) >> 2 & 1) == 0) && (LIFT_DATA_PTR_BYTE(0xac4518) != '\x02')) &&
     (*(int *)lift_load(&PTR_DemoCount_00bc44f8, 0, 8) < 0x708)) {
    if (LIFT_DATA_PTR_BYTE(0xac5800) == '\0') {
      iVar6 = Lib_CRIMovieManager_isplayMovie();
      puVar5 = (decltype(puVar5))lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8);
      puVar2 = (decltype(puVar2))lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
      if (iVar6 != 1) {
        uVar1 = *(ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x508);
        if (((uVar1 | 0xf000) & *(ushort *)lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8)) != 0) {
          *(undefined4 *)puVar4 = 0;
        }
        if ((*(ushort *)(puVar5 + 2) & uVar1) == 0) {
          iVar6 = *(int *)puVar4;
          *(int *)puVar4 = iVar6 + 1;
          if (0x706 < iVar6) {
            lVar7 = (decltype(lVar7))Title_SearchActionBuffer((_func_void_ACTIONDATA_ptr *)lift_load(&PTR_TitleOut_00bc5e18, 0, 8));
            if (lVar7 != 0) {
              *(undefined1 *)(lVar7 + 0x52) = 1;
            }
            *(undefined4 *)(*(long *)puVar2 + 0x504) = 0xffff0003;
            puVar8 = (undefined8 *)Title_GetActionBuffer();
            puVar4 = (decltype(puVar4))lift_load(&PTR_FieldMove_00bc3898, 0, 8);
            *(undefined4 *)(puVar8 + 2) = 2;
            *puVar8 = (undefined8)(puVar4);
            *(uint *)puVar3 = *(uint *)puVar3 | 0x2000;
          }
        }
        else {
          *(undefined4 *)puVar4 = 1;
        }
      }
    }
    else {
      *(undefined4 *)lift_load(&PTR_DemoCount_00bc44f8, 0, 8) = 0;
    }
  }
  return;
}


static lift_fn_register lift_reg_Title_DemoCheck(0x5e9b58UL, (void *)static_cast<void (*)()>(&Title_DemoCheck));
