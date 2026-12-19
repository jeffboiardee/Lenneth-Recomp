#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CCD @ 0x4fa0a4

/* CCD_CCD() */

void __thiscall CCD_CCD(CCD *self)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_pCd_00bc1068, 0, 8);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1420) + 0x10;
  *(CCD **)puVar1 = self;
  return;
}


static lift_fn_register lift_reg_CCD_CCD(0x3fa0a4UL, (void *)static_cast<void (*)(CCD *)>(&CCD_CCD));
