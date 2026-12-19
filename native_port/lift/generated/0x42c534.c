#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// UpdatePriceList @ 0x42c534

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* UpdatePriceList() */

undefined4 UpdatePriceList(void)

{
  unsigned char CVar1;
  undefined4 uVar2;
  
  if ((CDLCPriceGetter *)lift_load(&DAT_00c23fd8, 0, 8) == (CDLCPriceGetter *)0x0) {
    *(uint64_t *)&DAT_00c23fd8 = (uint64_t)(lift_new(0x18));
    *(undefined8 *)(lift_load(&DAT_00c23fd8, 0, 8) + 0x10) = 0;
    *(undefined8 *)lift_load(&DAT_00c23fd8, 0, 8) = 0;
    *(undefined4 *)(lift_load(&DAT_00c23fd8, 0, 8) + 7) = 0;
  }
  CDLCPriceGetter_Action(lift_load_arg(&DAT_00c23fd8));
  if (((unsigned char *)lift_load(&DAT_00c23fd8, 0, 8))[8] == (unsigned char)0x0) {
    uVar2 = 0;
  }
  else {
    CVar1 = ((unsigned char *)lift_load(&DAT_00c23fd8, 0, 8))[10];
    if ((CDLCPriceGetter *)lift_load(&DAT_00c23fd8, 0, 8) != (CDLCPriceGetter *)0x0) {
      lift_delete(lift_load_arg(&DAT_00c23fd8));
    }
    uVar2 = 0xffffffff;
    if (CVar1 == (unsigned char)0x0) {
      uVar2 = 1;
    }
    *(uint64_t *)&DAT_00c23fd8 = (uint64_t)((CDLCPriceGetter *)0x0);
  }
  return uVar2;
}


static lift_fn_register lift_reg_UpdatePriceList(0x32c534UL, (void *)static_cast<undefined4 (*)()>(&UpdatePriceList));
