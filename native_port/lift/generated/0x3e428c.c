#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x3e428c

/* CSprSSBP_Draw() */

void __thiscall CSprSSBP_Draw(CSprSSBP *self)

{
  StInfoSSAE *pSVar1;
  long lVar2;
  char cVar3;
  unsigned char CVar4;
  long *plVar5;
  long lVar6;
  long lVar7;
  
  lVar6 = 0;
  lVar7 = 0x94;
  CVar4 = ((unsigned char *)self)[0x91];
  while( true ) {
    if (CVar4 != (unsigned char)0x0) {
      pSVar1 = (StInfoSSAE *)(*(long *)((unsigned char *)self) + lVar6);
      if (((unsigned char *)pSVar1)[4] != (unsigned char)0x0) {
        lVar2 = *(long *)((unsigned char *)self) + lVar6;
        cVar3 = '\0';
        if (((unsigned char *)self)[0x10] != (unsigned char)0x0) {
          cVar3 = *(char *)(lVar2 + 0xa1);
        }
        if (*(long *)(lVar2 + 0x30) == 0) {
          if (*(FLabel **)(lVar2 + 0x8d8) != (FLabel *)0x0) {
            FLabel_setVisible(*(FLabel **)(lVar2 + 0x8d8),cVar3 != '\0');
          }
        }
        else {
          plVar5 = (long *)(*(long **)(*(long *)(lVar2 + 0x30) + 0x48));
          lift_icall((void *)(*plVar5 + 0x160), plVar5,cVar3 != '\0');
          if (cVar3 != '\0') {
            CSprSSBP_drawSprites(self,pSVar1);
          }
        }
      }
    }
    lVar7 = lVar7 + -1;
    lVar6 = lVar6 + 0x3138;
    if (lVar7 == 0) break;
    CVar4 = ((unsigned char *)self)[0x91];
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_Draw(0x2e428cUL, (void *)static_cast<void (*)(CSprSSBP *)>(&CSprSSBP_Draw));
