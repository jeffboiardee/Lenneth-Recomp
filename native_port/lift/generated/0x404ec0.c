#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SS5Manager @ 0x404ec0

/* ss_SS5Manager_dtor() */

void __thiscall ss_SS5Manager_dtor(SS5Manager *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  long lVar3;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2ea0) + 0x10;
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  if (0 < (long)puVar1 - (long)puVar2) {
    lVar3 = 0;
    do {
                    /* try { // try from 00404f0c to 00404f13 has its CatchHandler @ 00404f80 */
      lift_icall((void *)(*(long *)puVar2[lVar3] + 0x268), (long *)puVar2[lVar3],1);
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
      lVar3 = lVar3 + 1;
    } while (lVar3 < (long)puVar1 - (long)puVar2 >> 3);
  }
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  if (puVar2 != puVar1) {
    do {
                    /* try { // try from 00404f38 to 00404f3b has its CatchHandler @ 00404f7c */
      cocos2d_Ref_release((Ref *)*puVar2);
      puVar2 = (undefined8 *)(puVar2 + 1);
    } while (puVar2 != *(undefined8 **)(((unsigned char *)self) + 0x18));
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  }
  *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2;
  *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2;
  if (puVar2 != (undefined8 *)0x0) {
    *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2;
    lift_delete(puVar2);
  }
  cocos2d_Ref_dtor((Ref *)self);
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_dtor(0x304ec0UL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_dtor));
