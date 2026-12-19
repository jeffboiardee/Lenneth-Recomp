#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FileUtils @ 0x825624

/* cocos2d_FileUtils_dtor() */

void __thiscall cocos2d_FileUtils_dtor(FileUtils *self)

{
  byte bVar1;
  byte *pbVar2;
  undefined8 *puVar3;
  void *pvVar4;
  byte *pbVar5;
  byte *pbVar6;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2cb8) + 0x10;
  if ((((unsigned char *)self)[0xa0] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0xb0));
  }
  puVar3 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x88));
  while (puVar3 != (void *)0x0) {
    pvVar4 = (void *)*puVar3;
    if ((*(byte *)(puVar3 + 5) & 1) != 0) {
      lift_delete((void *)puVar3[7]);
    }
    if ((*(byte *)(puVar3 + 2) & 1) != 0) {
      lift_delete((void *)puVar3[4]);
    }
    lift_delete(puVar3);
    puVar3 = (undefined8 *)(pvVar4);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0x78);
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  if (pvVar4 != (void *)0x0) {
    lift_delete(pvVar4);
  }
  if ((((unsigned char *)self)[0x60] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x70));
  }
  pbVar6 = (byte *)(*(byte **)(((unsigned char *)self) + 0x48));
  if (pbVar6 != (byte *)0x0) {
    pbVar5 = (byte *)(*(byte **)(((unsigned char *)self) + 0x50));
    if (pbVar5 == pbVar6) {
      pbVar5 = (byte *)(pbVar6);
    }
    else {
      bVar1 = pbVar5[-0x18];
      pbVar2 = (byte *)(pbVar5 + -0x18);
      while( true ) {
        if ((bVar1 & 1) != 0) {
          lift_delete(*(void **)(pbVar5 + -8));
        }
        if (pbVar6 == pbVar2) break;
        bVar1 = pbVar2[-0x18];
        pbVar5 = (byte *)(pbVar2);
        pbVar2 = (byte *)(pbVar2 + -0x18);
      }
      pbVar5 = (byte *)(*(byte **)(((unsigned char *)self) + 0x48));
    }
    *(byte **)(((unsigned char *)self) + 0x50) = pbVar6;
    lift_delete(pbVar5);
  }
  pbVar6 = (byte *)(*(byte **)(((unsigned char *)self) + 0x30));
  if (pbVar6 != (byte *)0x0) {
    pbVar5 = (byte *)(*(byte **)(((unsigned char *)self) + 0x38));
    if (pbVar5 == pbVar6) {
      pbVar5 = (byte *)(pbVar6);
    }
    else {
      bVar1 = pbVar5[-0x18];
      pbVar2 = (byte *)(pbVar5 + -0x18);
      while( true ) {
        if ((bVar1 & 1) != 0) {
          lift_delete(*(void **)(pbVar5 + -8));
        }
        if (pbVar6 == pbVar2) break;
        bVar1 = pbVar2[-0x18];
        pbVar5 = (byte *)(pbVar2);
        pbVar2 = (byte *)(pbVar2 + -0x18);
      }
      pbVar5 = (byte *)(*(byte **)(((unsigned char *)self) + 0x30));
    }
    *(byte **)(((unsigned char *)self) + 0x38) = pbVar6;
    lift_delete(pbVar5);
  }
  puVar3 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x18));
  while (puVar3 != (void *)0x0) {
    pvVar4 = (void *)*puVar3;
    cocos2d_Value_dtor((Value *)(puVar3 + 5));
    if ((*(byte *)(puVar3 + 2) & 1) != 0) {
      lift_delete((void *)puVar3[4]);
    }
    lift_delete(puVar3);
    puVar3 = (undefined8 *)(pvVar4);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 8);
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if (pvVar4 == (void *)0x0) {
    return;
  }
  lift_delete(pvVar4);
  return;
}

static lift_fn_register lift_reg_cocos2d_FileUtils_dtor_725624(0x725624UL, (void *)static_cast<void (*)(FileUtils *)>(&cocos2d_FileUtils_dtor));
