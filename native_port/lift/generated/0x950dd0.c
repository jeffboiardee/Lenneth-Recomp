#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_user_version_check @ 0x950dd0

unsigned long lift_c_png_user_version_check(long param_1,long param_2) LIFT_C_LABEL("png_user_version_check");
unsigned long lift_c_png_user_version_check(long param_1,long param_2)

{
  bool bVar1;
  char cVar2;
  long lVar3;
  undefined8 uVar4;
  int iVar5;
  char cVar6;
  uint uVar7;
  undefined1 auStack_88 [128];
  long local_8;
  
  uVar7 = *(uint *)(param_1 + 0x168);
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_2 == 0) {
    uVar7 = uVar7 | 0x20000;
    *(uint *)(param_1 + 0x168) = uVar7;
  }
  else {
    lVar3 = 0;
    iVar5 = 0;
    do {
      cVar2 = (&DAT_00a655a0)[lVar3];
      if (*(char *)(param_2 + lVar3) == cVar2) {
        cVar6 = cVar2;
      }
      else {
        uVar7 = uVar7 | 0x20000;
        *(uint *)(param_1 + 0x168) = uVar7;
        cVar6 = *(char *)(param_2 + lVar3);
      }
      lVar3 = lVar3 + 1;
      if (cVar6 == '.') {
        iVar5 = iVar5 + 1;
      }
    } while ((cVar6 != '\0' && cVar2 != '\0') && (iVar5 < 2));
  }
  bVar1 = (uVar7 >> 0x11 & 1) == 0;
  if (!bVar1) {
    uVar4 = (decltype(uVar4))png_safecat(auStack_88,0x80,0,"Application built with libpng-");
    uVar4 = (decltype(uVar4))png_safecat(auStack_88,0x80,uVar4,param_2);
    uVar4 = (decltype(uVar4))png_safecat(auStack_88,0x80,uVar4," but running with ");
    png_safecat(auStack_88,0x80,uVar4,&DAT_00a655a0);
    png_warning(param_1,auStack_88);
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar1;
}

static lift_fn_register lift_reg_lift_c_png_user_version_check_850dd0(0x850dd0UL, (void *)static_cast<unsigned long (*)(long, long)>(&lift_c_png_user_version_check));
