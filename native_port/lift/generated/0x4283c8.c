#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateScreen @ 0x4283c8

/* CMenuNewGame_updateScreen() */

void __thiscall CMenuNewGame_updateScreen(CMenuNewGame *self)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  undefined8 *puVar5;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0xb4);
  puVar5 = (undefined8 *)lift_load(&PTR_WordNewGameEasy_00bc1b00, 0, 8);
  if (iVar1 == 0) {
    bVar4 = false;
    bVar3 = false;
    bVar2 = true;
  }
  else if (iVar1 == 2) {
    bVar2 = false;
    bVar4 = false;
    bVar3 = true;
    puVar5 = (undefined8 *)lift_load(&PTR_WordNewGameHard_00bc2658, 0, 8);
  }
  else {
    if (iVar1 != 1) goto LAB_00428464;
    bVar2 = false;
    bVar3 = false;
    bVar4 = true;
    puVar5 = (undefined8 *)lift_load(&PTR_WordNewGameNormal_00bc27d8, 0, 8);
  }
  CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),bVar2,false);
  CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),bVar4,false);
  CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),bVar3,false);
LAB_00428464:
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x0,"%s",*puVar5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x1,"%s",puVar5[1]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x2,"%s",puVar5[2]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x3,"%s",puVar5[3]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x4,"%s",puVar5[4]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x5,"%s",puVar5[5]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x6,"%s",puVar5[6]);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x7,"%s",puVar5[7]);
  return;
}


static lift_fn_register lift_reg_CMenuNewGame_updateScreen(0x3283c8UL, (void *)static_cast<void (*)(CMenuNewGame *)>(&CMenuNewGame_updateScreen));
