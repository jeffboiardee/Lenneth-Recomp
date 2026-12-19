#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Clean @ 0x3e46c0

/* CSprSSBP_StInfoSSAE_Clean() */

void __thiscall CSprSSBP_StInfoSSAE_Clean(StInfoSSAE *self)

{
  long lVar1;
  int iVar2;
  long *plVar3;
  void *pvVar4;
  FLabel *this_00;
  uint uVar5;
  long lVar6;
  
  ((unsigned char *)self)[4] = (unsigned char)0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30fc) = 0x0;
  if (*(long *)(((unsigned char *)self) + 0x30) != 0) {
    iVar2 = cocos2d_Ref_getReferenceCount(*(Ref **)(*(long *)(((unsigned char *)self) + 0x30) + 0x48));
    pvVar4 = *(void **)(((unsigned char *)self) + 0x30);
    if (iVar2 != 1) {
      uVar5 = 0;
      do {
        cocos2d_Ref_release(*(Ref **)((long)pvVar4 + 0x48));
        uVar5 = uVar5 + 1;
        iVar2 = cocos2d_Ref_getReferenceCount(*(Ref **)(*(long *)(((unsigned char *)self) + 0x30) + 0x48));
        pvVar4 = *(void **)(((unsigned char *)self) + 0x30);
      } while (uVar5 < iVar2 - 1U);
    }
    if (pvVar4 != (void *)0x0) {
      plVar3 = (long *)(*(long **)((long)pvVar4 + 0x48));
      if (plVar3 != (long *)0x0) {
                    /* try { // try from 003e4740 to 003e4747 has its CatchHandler @ 003e4860 */
        lift_icall((void *)(*plVar3 + 0x268), plVar3,1);
      }
      lift_delete(pvVar4);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  }
  ((unsigned char *)self)[200] = (unsigned char)0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x128) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x148) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x168) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x188) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1a8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1c8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1e8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x208) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x228) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x248) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x268) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x288) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2a8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2c8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x308) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x328) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x348) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x368) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x388) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x3a8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x3c8) = 0x0;
  ((unsigned char *)self)[1000] = (unsigned char)0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x408) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x428) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x448) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x468) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x488) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4a8) = 0x0;
  memset(((unsigned char *)self) + 0x4d0,0,0x400);
  lVar6 = -0x2800;
  do {
    this_00 = (FLabel *)(*(FLabel **)(((unsigned char *)self) + lVar6 + 0x30d8));
    if (this_00 != (FLabel *)0x0) {
      FLabel_dtor(this_00);
      lift_delete(this_00);
    }
    lVar1 = lVar6 + 0x50;
    *(undefined8 *)(((unsigned char *)self) + lVar6 + 0x30d8) = 0;
    lVar6 = lVar1;
  } while (lVar1 != 0);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30d8) = 0x0;
  if (*(long *)(((unsigned char *)self) + 0x3100) != 0) {
    lift_icall((void *)(**(long **)(*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x270), *(long **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),*(long *)(((unsigned char *)self) + 0x3100),1);
  }
  CSprSSBP_StInfoSSAE_init(self);
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_Clean(0x2e46c0UL, (void *)static_cast<void (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_Clean));
