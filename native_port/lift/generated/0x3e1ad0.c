#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Lib_MultiInput @ 0x3e1ad0

/* fine_lib_Lib_MultiInput_dtor() */

void __thiscall fine_lib_Lib_MultiInput_dtor(Lib_MultiInput *self)

{
  void *pvVar1;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1c30) + 0x10;
  if (*(void **)(((unsigned char *)self) + 0x18) != (void *)0x0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x18));
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0xe0);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0xe8) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 200);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0xd0) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0xb0);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0xb8) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0x98);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0xa0) = pvVar1;
    lift_delete(pvVar1);
  }
  if (*(void **)(((unsigned char *)self) + 0x80) != (void *)0x0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x80));
  }
  if (*(void **)(((unsigned char *)self) + 0x68) != (void *)0x0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x68));
  }
  if (*(void **)(((unsigned char *)self) + 0x50) != (void *)0x0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x50));
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0x38);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x40) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0x20);
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x28) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_dtor(0x2e1ad0UL, (void *)static_cast<void (*)(Lib_MultiInput *)>(&fine_lib_Lib_MultiInput_dtor));
