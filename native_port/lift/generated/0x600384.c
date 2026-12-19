#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x600384

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlEndW_initvars_init() */

extern "C" void BtlEndW_initvars_init(void)

{
  DAT_00d521d4 = 0;
  DAT_00d521d8 = 0;
  uRam0000000000d521f0 = 0;
  DAT_00d521e8 = 0;
  uRam0000000000d52200 = 0;
  _DAT_00d521f8 = 0;
  uRam0000000000d52210 = 0;
  _DAT_00d52208 = 0;
  uRam0000000000d52220 = 0;
  _DAT_00d52218 = 0;
  DAT_00d521dc = 0;
  DAT_00d521e0 = 0;
  DAT_00d52228 = 0;
  DAT_00d52290 = 0;
  DAT_00d52229 = 0;
  DAT_00d52298 = 0;
  DAT_00d52240 = 0;
  DAT_00d52244 = 0;
  DAT_00d52248 = 0;
  DAT_00d522e0 = 0;
  DAT_00d52278 = 0;
  DAT_00d52270 = 0;
  uRam0000000000d52288 = 0;
  DAT_00d52280 = 0;
  DAT_00d52258 = 0;
  DAT_00d52250 = 0;
  uRam0000000000d52268 = 0;
  DAT_00d52260 = 0;
  DAT_00d522c8 = 0;
  DAT_00d522c0 = 0;
  uRam0000000000d522d8 = 0;
  DAT_00d522d0 = 0;
  DAT_00d522a8 = 0;
  DAT_00d522a0 = 0;
  uRam0000000000d522b8 = 0;
  DAT_00d522b0 = 0;
  DAT_00d522f0 = 0;
  DAT_00d5223c = 0;
  DAT_00d522f8 = 0;
  DAT_00d522e8 = 0;
  DAT_00d522ec = 0;
  DAT_00d52234 = 0;
  DAT_00d52230 = 0;
  DAT_00d52238 = 0;
  return;
}


static lift_fn_register lift_reg_BtlEndW_initvars_init(0x500384UL, (void *)static_cast<void (*)()>(&BtlEndW_initvars_init));
