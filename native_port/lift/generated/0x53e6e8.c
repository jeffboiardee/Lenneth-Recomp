#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x53e6e8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Field_FldAtr_initvars_init() */

extern "C" void Field_FldAtr_initvars_init(void)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  *(undefined8 *)lift_load(&PTR_pATR_00bc5ae8, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_pShadow_00bc0768, 0, 8);
  DAT_00d48dc8 = 0;
  DAT_00d48dcc = 0;
  DAT_00d48dd0 = 0;
  DAT_00d48dd4 = 0;
  DAT_00d48dd8 = 0;
  DAT_00d48ddc = 0;
  DAT_00d48de8 = 0;
  DAT_00d48de0 = 0;
  uRam0000000000d48df8 = 0;
  DAT_00d48df0 = 0;
  uRam0000000000d48e08 = 0;
  _DAT_00d48e00 = 0;
  uRam0000000000d48e18 = 0;
  _DAT_00d48e10 = 0;
  _DAT_00d48e28 = 0;
  _DAT_00d48e20 = 0;
  _DAT_00d48e38 = 0;
  _DAT_00d48e30 = 0;
  uRam0000000000d48e48 = 0;
  _DAT_00d48e40 = 0;
  uRam0000000000d48e58 = 0;
  _DAT_00d48e50 = 0;
  uRam0000000000d48e68 = 0;
  _DAT_00d48e60 = 0;
  uRam0000000000d48e78 = 0;
  _DAT_00d48e70 = 0;
  uRam0000000000d48e88 = 0;
  _DAT_00d48e80 = 0;
  uRam0000000000d48e98 = 0;
  _DAT_00d48e90 = 0;
  uRam0000000000d48ec8 = 0;
  _DAT_00d48ec0 = 0;
  uRam0000000000d48ed8 = 0;
  _DAT_00d48ed0 = 0;
  DAT_00d48ea8 = 0;
  DAT_00d48ea0 = 0;
  uRam0000000000d48eb8 = 0;
  DAT_00d48eb0 = 0;
  *(undefined8 *)((*(unsigned char **)&PTR_pShadow_00bc0768) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 0x18) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  uVar2 = (decltype(uVar2))xpGetSPADAddress();
  *(undefined8 *)lift_load(&PTR_g_fldAtrSPad_00bbfde0, 0, 8) = uVar2;
  return;
}


static lift_fn_register lift_reg_Field_FldAtr_initvars_init(0x43e6e8UL, (void *)static_cast<void (*)()>(&Field_FldAtr_initvars_init));
