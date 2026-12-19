#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectModel @ 0x40cad0

/* ss_SsEffectModel_dtor() */

void __thiscall ss_SsEffectModel_dtor__0x40cad0(SsEffectModel *self)

{
  unsigned char SVar1;
  void *pvVar2;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3058) + 0x10;
  if (*(long **)(((unsigned char *)self) + 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 8) + 8), *(long **)(((unsigned char *)self) + 8));
  }
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if ((((unsigned char *)self)[0x50] & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x38];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0x60));
    SVar1 = ((unsigned char *)self)[0x38];
  }
  if (((byte)SVar1 & 1) == 0) {
    pvVar2 = *(void **)(((unsigned char *)self) + 0x10);
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0x48));
    pvVar2 = *(void **)(((unsigned char *)self) + 0x10);
  }
  if (pvVar2 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x18) = pvVar2;
    lift_delete(pvVar2);
  }
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectModel_dtor__0x40cad0(0x30cad0UL, (void *)static_cast<void (*)(SsEffectModel *)>(&ss_SsEffectModel_dtor__0x40cad0));
