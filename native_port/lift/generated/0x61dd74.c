#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x61dd74

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlSce_initvars_init() */

extern "C" void BtlSce_initvars_init(void)

{
  PageWaitButton *self;
  
  self = (BtlSce_initvars_decltype(self))lift_load(&DAT_00d52630, 0, 8);
  DAT_00d525c0 = 0;
  DAT_00d52598 = 0;
  DAT_00d5259c = 0;
  _DAT_00d52638 = 0;
  DAT_00d525a0 = 0;
  DAT_00d525e4 = 0;
  DAT_00d52628 = 0;
  _DAT_00d525f0 = 0;
  _DAT_00d525e8 = 0;
  uRam0000000000d52600 = 0;
  _DAT_00d525f8 = 0;
  _DAT_00d52610 = 0;
  _DAT_00d52608 = 0;
  uRam0000000000d52620 = 0;
  _DAT_00d52618 = 0;
  DAT_00d525a4 = 0;
  DAT_00d525e0 = 0;
  DAT_00d525a8 = 0;
  DAT_00d525dc = 0;
  DAT_00d525ac = 0;
  DAT_00d525b0 = 0;
  DAT_00d525d8 = 0;
  _DAT_00d525d4 = 0;
  DAT_00d525d0 = 0;
  DAT_00d525c8 = 0;
  DAT_00d525cc = 0;
  DAT_00d525b4 = 0;
  DAT_00d525b8 = 0;
  *(undefined8 *)lift_load(&PTR_sce_voice_00bc5360, 0, 8) = 0;
  if (self != (PageWaitButton *)0x0) {
    PageWaitButton_dtor(self);
    lift_delete(self);
  }
  *(uint64_t *)&DAT_00d52630 = (uint64_t)((PageWaitButton *)0x0);
  return;
}


static lift_fn_register lift_reg_BtlSce_initvars_init(0x51dd74UL, (void *)static_cast<void (*)()>(&BtlSce_initvars_init));
