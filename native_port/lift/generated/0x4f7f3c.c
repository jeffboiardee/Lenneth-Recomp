#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~XpPicture @ 0x4f7f3c

/* XpPicture_dtor() */

void __thiscall XpPicture_dtor(XpPicture *self)

{
  void *pvVar1;
  uint *puVar2;
  
  if (*(void **)self != *(void **)(((unsigned char *)self) + 8)) {
                    /* try { // try from 004f7f5c to 004f7f73 has its CatchHandler @ 004f7fc4 */
    xpLibgpu_removeTexCache((uint)*(ushort *)(((unsigned char *)self) + 0x38),*(void **)self);
  }
  puVar2 = (uint *)(*(uint **)(((unsigned char *)self) + 0x18));
  if (puVar2 != *(uint **)(((unsigned char *)self) + 0x20)) {
    xpLibgpu_removeClutCache((uint)*(ushort *)(((unsigned char *)self) + 0x3a),puVar2);
    puVar2 = (uint *)(*(uint **)(((unsigned char *)self) + 0x18));
  }
  pvVar1 = *(void **)self;
  *(undefined4 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x44) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(void **)(((unsigned char *)self) + 8) = pvVar1;
  *(uint **)(((unsigned char *)self) + 0x20) = puVar2;
  if (puVar2 != (uint *)0x0) {
    *(uint **)(((unsigned char *)self) + 0x20) = puVar2;
    lift_delete(puVar2);
    pvVar1 = *(void **)self;
  }
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 8) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_XpPicture_dtor(0x3f7f3cUL, (void *)static_cast<void (*)(XpPicture *)>(&XpPicture_dtor));
