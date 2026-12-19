#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x62d9e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlAct_initvars_init() */

extern "C" void BtlAct_initvars_init(void)

{
  _DAT_00c0fd06 = _s_PPp___00a13c58;
  DAT_00c0fcfa = (decltype(lift_load_arg(&DAT_00c0fcfa)))lift_load(&DAT_00a13c50, 0, 8);
  *(undefined8 *)lift_load(&PTR_sp_seobj_00bbfe30, 0, 8) = 0;
  DAT_00c0fd02 = 0x1fa00800;
  DAT_00d52660 = 0;
  DAT_00c0fd16 = 0x6410;
  DAT_00c0fcf8 = 0x400;
  DAT_00c0fd18 = 0;
  DAT_00c0fd0e = (decltype(lift_load_arg(&DAT_00c0fd0e)))lift_load(&DAT_00a13c60, 0, 8);
  DAT_00c0fd33 = 0xc8a001010c803c0f;
  DAT_00c0fd4a = 0x20001000;
  DAT_00c0fd57 = 0x508e01010c801e10;
  DAT_00c0fd5f = 0x46;
  DAT_00c0fd26 = 0x10001000;
  DAT_00c0fd6e = 0x10001000;
  DAT_00c0fd1c = 0x400;
  DAT_00c0fd40 = 0x400;
  DAT_00c0fd64 = 0x400;
  DAT_00c0fd2a = 0x4040;
  DAT_00c0fd2c = 0x80;
  _DAT_00c0fd2d = 0;
  DAT_00c0fd31 = 0;
  DAT_00c0fd3b = 0x6e;
  DAT_00c0fd4e = 0x4040;
  DAT_00c0fd50 = 0x80;
  _DAT_00c0fd51 = 0;
  DAT_00c0fd55 = 0;
  DAT_00c0fd72 = 0x4040;
  DAT_00c0fd74 = 0x80;
  DAT_00c0fd75 = 0;
  DAT_00c0fd79 = 0;
  DAT_00c0fd7b = 0x96a001010c803c0f;
  DAT_00c0fd1e = (decltype(lift_load_arg(&DAT_00c0fd1e)))lift_load(&DAT_00a13c68, 0, 8);
  DAT_00c0fd42 = (decltype(lift_load_arg(&DAT_00c0fd42)))lift_load(&DAT_00a13c70, 0, 8);
  DAT_00c0fd66 = (decltype(lift_load_arg(&DAT_00c0fd66)))lift_load(&DAT_00a13c68, 0, 8);
  DAT_00c0fd83 = 0x6e;
  return;
}


static lift_fn_register lift_reg_BtlAct_initvars_init(0x52d9e4UL, (void *)static_cast<void (*)()>(&BtlAct_initvars_init));
