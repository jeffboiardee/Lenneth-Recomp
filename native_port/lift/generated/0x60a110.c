#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x60a110

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlAtEfc_initvars_init() */

extern "C" void BtlAtEfc_initvars_init(void)

{
  undefined *puVar1;
  XpPicture *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_battle_fontAscii8Texture_00bc5f90, 0, 8);
  DAT_00c0f95f = 0x8001011805280f;
  DAT_00c0f94a = (decltype(lift_load_arg(&DAT_00c0f94a)))lift_load(&DAT_00a129f0, 0, 8);
  DAT_00c0f948 = 0x400;
  DAT_00c0f952 = 0x1d481000;
  DAT_00c0f956 = 0xc050;
  DAT_00c0f958 = 0x70;
  _DAT_00c0f959 = 0;
  DAT_00c0f95d = 0;
  DAT_00c0f967 = 0x78;
  DAT_00c0f96c = 0x400;
  DAT_00c0f976 = 0x1d481000;
  DAT_00c0f97a = 0xc050;
  DAT_00c0f97c = 0x70;
  _DAT_00c0f97d = 0;
  DAT_00c0f981 = 0;
  DAT_00c0f983 = 0x8004010306280f;
  DAT_00c0f98b = 100;
  DAT_00c0f96e = (decltype(lift_load_arg(&DAT_00c0f96e)))lift_load(&DAT_00a129f8, 0, 8);
  DAT_00c0f9af = 0x78;
  DAT_00c0f990 = 0x400;
  DAT_00c0f9b4 = 0x400;
  DAT_00c0f992 = (decltype(lift_load_arg(&DAT_00c0f992)))lift_load(&DAT_00a12a00, 0, 8);
  self = (XpPicture *)(*(XpPicture **)lift_load(&PTR_g_battle_fontAscii8Texture_00bc5f90, 0, 8));
  DAT_00c0f99a = 0x1d481000;
  DAT_00c0f99e = 0xc050;
  DAT_00c0f9a0 = 0x70;
  _DAT_00c0f9a1 = 0;
  DAT_00c0f9a5 = 0;
  DAT_00c0f9a7 = 0x8004010306280f;
  DAT_00c0f9be = 0x1d481000;
  DAT_00c0f9c2 = 0xc050;
  DAT_00c0f9c4 = 0x70;
  _DAT_00c0f9c5 = 0;
  DAT_00c0f9c9 = 0;
  DAT_00c0f9cb = 0x8004010306280f;
  DAT_00c0f9b6 = (decltype(lift_load_arg(&DAT_00c0f9b6)))lift_load(&DAT_00a12a08, 0, 8);
  DAT_00c0f9d3 = 100;
  if (self != (XpPicture *)0x0) {
    XpPicture_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_BtlAtEfc_initvars_init(0x50a110UL, (void *)static_cast<void (*)()>(&BtlAtEfc_initvars_init));
