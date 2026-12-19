#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectBehavior @ 0x40c9a0

/* ss_SsEffectBehavior_dtor() */

void __thiscall ss_SsEffectBehavior_dtor(SsEffectBehavior *self)

{
  unsigned char SVar1;
  void *pvVar2;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1fc8) + 0x10;
  if ((((unsigned char *)self)[0x98] & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x80];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0xa8));
    SVar1 = ((unsigned char *)self)[0x80];
  }
  if (((byte)SVar1 & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x68];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0x90));
    SVar1 = ((unsigned char *)self)[0x68];
  }
  if (((byte)SVar1 & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x48];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0x78));
    SVar1 = ((unsigned char *)self)[0x48];
  }
  if (((byte)SVar1 & 1) == 0) {
    pvVar2 = *(void **)(((unsigned char *)self) + 8);
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0x58));
    pvVar2 = *(void **)(((unsigned char *)self) + 8);
  }
  if (pvVar2 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x10) = pvVar2;
  lift_delete(pvVar2);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectBehavior_dtor(0x30c9a0UL, (void *)static_cast<void (*)(SsEffectBehavior *)>(&ss_SsEffectBehavior_dtor));
