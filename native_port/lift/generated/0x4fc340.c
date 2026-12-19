#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CCommonMemory @ 0x4fc340

/* CCommonMemory_CCommonMemory() */

void __thiscall CCommonMemory_CCommonMemory(CCommonMemory *self)

{
  void *pvVar1;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1570) + 0x10;
  pvVar1 = malloc(0x2714);
  *(void **)(((unsigned char *)self) + 8) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0x2714;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0x2714);
  }
  pvVar1 = malloc(0x1338);
  *(void **)(((unsigned char *)self) + 0x18) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 1;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0x1338);
  }
  pvVar1 = malloc(0xb400);
  *(void **)(((unsigned char *)self) + 0x28) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0x90;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0xb400);
  }
  pvVar1 = malloc(0x6900);
  *(void **)(((unsigned char *)self) + 0x38) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0x60;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0x6900);
  }
  pvVar1 = malloc(0x600);
  *(void **)(((unsigned char *)self) + 0x48) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0x20;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0x600);
  }
  pvVar1 = malloc(0x4000);
  *(void **)(((unsigned char *)self) + 0x58) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0x2000;
  if (pvVar1 != (void *)0x0) {
    memset(pvVar1,0,0x4000);
  }
  pvVar1 = malloc(0x170c);
  *(void **)(((unsigned char *)self) + 0x68) = pvVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0x19;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  memset(pvVar1,0,0x170c);
  return;
}


static lift_fn_register lift_reg_CCommonMemory_CCommonMemory(0x3fc340UL, (void *)static_cast<void (*)(CCommonMemory *)>(&CCommonMemory_CCommonMemory));
