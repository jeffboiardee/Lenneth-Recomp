#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5285e8

/* Camp_CTCFCfg_initvars_init() */

extern "C" void Camp_CTCFCfg_initvars_init(void)

{
  *(undefined2 *)lift_load(&PTR_CampPadDecision_00bc19b0, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadCancel_00bc27c0, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadCamp_00bc2840, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadCrystal_00bc4a38, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadMiniMap_00bc4110, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadBackCon_00bc5ff0, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_CampPadMsgCut_00bc3db0, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_CampWindowColor_00bc4be0, 0, 8) = 0;
  LIFT_DATA_PTR_BYTE(0xac0088) = 0;
  LIFT_DATA_PTR_BYTE(0xac4900) = 0;
  *(undefined2 *)lift_load(&PTR_CampShinePerWork_00bc3438, 0, 8) = 0;
  LIFT_DATA_PTR_BYTE(0xac1e90) = 0;
  LIFT_DATA_PTR_BYTE(0xac2478) = 0;
  LIFT_DATA_PTR_BYTE(0xac3010) = 0;
  LIFT_DATA_PTR_BYTE(0xac5bd8) = 0;
  return;
}


static lift_fn_register lift_reg_Camp_CTCFCfg_initvars_init(0x4285e8UL, (void *)static_cast<void (*)()>(&Camp_CTCFCfg_initvars_init));
