#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CommonDialogTextDisp @ 0x4bae24

/* CommonDialogTextDisp_dtor() */

void __thiscall CommonDialogTextDisp_dtor(CommonDialogTextDisp *self)

{
  byte bVar1;
  byte *pbVar2;
  undefined8 *puVar3;
  byte *pbVar4;
  FLabel *this_00;
  byte *pbVar5;
  long lVar6;
  ulong uVar7;
  
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc20c0) + 0x10;
  if (*(undefined8 **)(((unsigned char *)self) + 0x18) != puVar3) {
    lVar6 = 0;
    uVar7 = 0;
    this_00 = (FLabel *)*puVar3;
    while( true ) {
      if (this_00 != (FLabel *)0x0) {
        FLabel_dtor(this_00);
        lift_delete(this_00);
        puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
      }
      *(undefined8 *)((long)puVar3 + lVar6) = 0;
      puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
      uVar7 = uVar7 + 1;
      lVar6 = lVar6 + 0x10;
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x18) - (long)puVar3 >> 4) <= uVar7) break;
      this_00 = (FLabel *)(*(FLabel **)((long)puVar3 + lVar6));
    }
  }
  pbVar5 = (byte *)(*(byte **)(((unsigned char *)self) + 0x28));
  if (pbVar5 != (byte *)0x0) {
    pbVar4 = (byte *)(*(byte **)(((unsigned char *)self) + 0x30));
    if (pbVar4 == pbVar5) {
      pbVar4 = (byte *)(pbVar5);
    }
    else {
      bVar1 = pbVar4[-0x38];
      pbVar2 = (byte *)(pbVar4 + -0x38);
      while( true ) {
        if ((bVar1 & 1) != 0) {
          lift_delete(*(void **)(pbVar4 + -0x28));
        }
        if (pbVar5 == pbVar2) break;
        bVar1 = pbVar2[-0x38];
        pbVar4 = (byte *)(pbVar2);
        pbVar2 = (byte *)(pbVar2 + -0x38);
      }
      pbVar4 = (byte *)(*(byte **)(((unsigned char *)self) + 0x28));
    }
    *(byte **)(((unsigned char *)self) + 0x30) = pbVar5;
    lift_delete(pbVar4);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  }
  if (puVar3 == (undefined8 *)0x0) {
    return;
  }
  *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar3;
  lift_delete(puVar3);
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_dtor(0x3bae24UL, (void *)static_cast<void (*)(CommonDialogTextDisp *)>(&CommonDialogTextDisp_dtor));
