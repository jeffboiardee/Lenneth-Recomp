#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x675a3c

/* lorent_initvars_init() */

extern "C" void lorent_initvars_init(void)

{
  undefined *puVar1;
  
  *(undefined4 *)lift_load(&PTR_fw_mid_00bc3458, 0, 8) = 0;
  *(undefined8 *)lift_load(&PTR_stadh_00bc2b48, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_csx_00bc5de0, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_ctx_00bc3590, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_csy_00bc5150, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cty_00bc2900, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cpmov_00bc4558, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cpwave_00bc4cf0, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_st_zan_00bc1e78, 0, 8);
  *(undefined8 *)((*(unsigned char **)&PTR_st_zan_00bc1e78) + 8) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined2 *)lift_load(&PTR_zan_cnt_00bc34d8, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_lorent_initvars_init(0x575a3cUL, (void *)static_cast<void (*)()>(&lorent_initvars_init));
