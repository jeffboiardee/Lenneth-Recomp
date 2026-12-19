#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CellCache @ 0x40dacc

/* ss_CellCache_dtor() */

void __thiscall ss_CellCache_dtor(CellCache *self)

{
  byte bVar1;
  byte *pbVar2;
  void *pvVar3;
  byte *pbVar4;
  byte *pbVar5;
  
                    /* try { // try from 0040dae0 to 0040dae3 has its CatchHandler @ 0040db74 */
  ss_CellCache_releseReference(self);
  pvVar3 = *(void **)(((unsigned char *)self) + 0x30);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x38) = pvVar3;
    lift_delete(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x18);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x20) = pvVar3;
    lift_delete(pvVar3);
  }
  pbVar5 = (byte *)(*(byte **)self);
  if (pbVar5 == (byte *)0x0) {
    return;
  }
  pbVar4 = (byte *)(*(byte **)(((unsigned char *)self) + 8));
  if (pbVar4 == pbVar5) {
    pbVar4 = (byte *)(pbVar5);
  }
  else {
    bVar1 = pbVar4[-0x18];
    pbVar2 = (byte *)(pbVar4 + -0x18);
    while( true ) {
      if ((bVar1 & 1) != 0) {
        lift_delete(*(void **)(pbVar4 + -8));
      }
      if (pbVar5 == pbVar2) break;
      bVar1 = pbVar2[-0x18];
      pbVar4 = (byte *)(pbVar2);
      pbVar2 = (byte *)(pbVar2 + -0x18);
    }
    pbVar4 = (byte *)(*(byte **)self);
  }
  *(byte **)(((unsigned char *)self) + 8) = pbVar5;
  lift_delete(pbVar4);
  return;
}


static lift_fn_register lift_reg_ss_CellCache_dtor(0x30daccUL, (void *)static_cast<void (*)(CellCache *)>(&ss_CellCache_dtor));
