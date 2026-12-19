#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectEmitter @ 0x41411c

/* ss_SsEffectEmitter_dtor() */

void __thiscall ss_SsEffectEmitter_dtor(SsEffectEmitter *self)

{
  void *pvVar1;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2c30) + 0x10;
  if (*(void **)(((unsigned char *)self) + 0x1c0) != (void *)0x0) {
    operator_delete__(*(void **)(((unsigned char *)self) + 0x1c0));
  }
  if (*(void **)(((unsigned char *)self) + 0x1d8) != (void *)0x0) {
    operator_delete__(*(void **)(((unsigned char *)self) + 0x1d8));
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0x1a8);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x1b0) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 400);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x198) = pvVar1;
    lift_delete(pvVar1);
  }
  if ((((unsigned char *)self)[0x50] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x60));
  }
  if ((((unsigned char *)self)[0x30] & 1) == 0) {
    return;
  }
  lift_delete(*(void **)(((unsigned char *)self) + 0x40));
  return;
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_dtor(0x31411cUL, (void *)static_cast<void (*)(SsEffectEmitter *)>(&ss_SsEffectEmitter_dtor));
