#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderEmitter @ 0x4102b0

/* ss_SsEffectRenderEmitter_dtor() */

void __thiscall ss_SsEffectRenderEmitter_dtor(SsEffectRenderEmitter *self)

{
  unsigned char SVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar3 = *(void **)(((unsigned char *)self) + 0xb8);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc12f0) + 0x10;
  if (pvVar3 != (void *)0x0) {
    pvVar2 = *(void **)((long)pvVar3 + 0x20);
    *(void **)((long)pvVar3 + 0x28) = pvVar2;
    if (pvVar2 != (void *)0x0) {
      *(void **)((long)pvVar3 + 0x28) = pvVar2;
      lift_delete(pvVar2);
    }
    lift_delete(pvVar3);
  }
  if ((((unsigned char *)self)[0xe0] & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x98];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0xf0));
    SVar1 = ((unsigned char *)self)[0x98];
  }
  if (((byte)SVar1 & 1) == 0) {
    SVar1 = ((unsigned char *)self)[0x78];
  }
  else {
    lift_delete(*(void **)(((unsigned char *)self) + 0xa8));
    SVar1 = ((unsigned char *)self)[0x78];
  }
  if (((byte)SVar1 & 1) == 0) {
    return;
  }
  lift_delete(*(void **)(((unsigned char *)self) + 0x88));
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_dtor(0x3102b0UL, (void *)static_cast<void (*)(SsEffectRenderEmitter *)>(&ss_SsEffectRenderEmitter_dtor));
