#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CursolMain @ 0x503230

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* CursolMain() */

void CursolMain(void)

{
  undefined *puVar1;
  long lVar2;
  code *UNRECOVERED_JUMPTABLE;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  if ((*(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) & 0x8240) == 0) {
    if (PTR_CtrlWaitCount_00bc0510 == '\0') {
      if (((((*(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) >> 0xd & 1) == 0) &&
           (lVar2 = (decltype(lVar2))Camp_SearchActionBuffer((_func_void_ACTIONDATA_ptr *)lift_load(&PTR_CampCursorMove_00bc2828, 0, 8)), lVar2 == 0
           )) && ((*(uint *)puVar1 >> 1 & 1) == 0)) &&
         ((((*(uint *)puVar1 & 0x10000004) == 0 && (*(ushort *)((*(unsigned char **)&PTR_Ctrl1_00bc5eb0) + 4) < 0x1000))
          && ((UNRECOVERED_JUMPTABLE =
                    *(void **)(*(long *)lift_load(&PTR_CommandData_00bc1298, 0, 8) +
                               (long)*(short *)lift_load(&PTR_CommandCode_00bc04d0, 0, 8) * 0x30 + 8),
              UNRECOVERED_JUMPTABLE != (void *)0x0 &&
              ((*(ushort *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x50a) &
               *(ushort *)((*(unsigned char **)&PTR_Ctrl1_00bc5eb0) + 2)) != 0)))))) {
                    /* WARNING: Could not recover jumptable at 0x00503304. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)(0);
        return;
      }
    }
    else {
      PTR_CtrlWaitCount_00bc0510 = *(*(unsigned char **)&PTR_CtrlWaitCount_00bc0510) + -1;
    }
  }
  return;
}


static lift_fn_register lift_reg_CursolMain(0x403230UL, (void *)static_cast<void (*)()>(&CursolMain));
