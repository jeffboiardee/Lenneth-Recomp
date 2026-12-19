#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOrder @ 0x4cc564

/* FontCharManager_CHAR_DATA_setOrder(int) */

void __thiscall FontCharManager_CHAR_DATA_setOrder(CHAR_DATA *self,int param_1)

{
  int iVar1;
  long lVar2;
  long *plVar3;
  long lVar4;
  long *plVar5;
  
  iVar1 = 2;
  if (param_1 != 0) {
    iVar1 = param_1;
  }
  if ((iVar1 != *(int *)(((unsigned char *)self) + 100)) || ((*(unsigned char *)lift_load(&PTR_s_ini_00bc31c8, 0, 8)) != '\0')) {
    *(int *)(((unsigned char *)self) + 100) = iVar1;
    if ((*(long **)(((unsigned char *)self) + 0x10) != (long *)0x0) &&
       (lVar2 = lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x250), *(long **)(((unsigned char *)self) + 0x10)), lVar2 != 0)) {
      plVar3 = (long *)lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x250), *(long **)(((unsigned char *)self) + 0x10));
      lift_icall((void *)(*plVar3 + 0x298), plVar3,*(undefined8 *)(((unsigned char *)self) + 0x10),iVar1);
    }
    if ((*(long **)(((unsigned char *)self) + 0x18) != (long *)0x0) &&
       (lVar2 = lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x250), *(long **)(((unsigned char *)self) + 0x18)), lVar2 != 0)) {
      plVar3 = (long *)lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x250), *(long **)(((unsigned char *)self) + 0x18));
      lift_icall((void *)(*plVar3 + 0x298), plVar3,*(undefined8 *)(((unsigned char *)self) + 0x18),iVar1 + -2);
    }
    lVar2 = 0;
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x20));
    while( true ) {
      if ((plVar3 != (long *)0x0) && (lVar4 = lift_icall((void *)(*plVar3 + 0x250), plVar3), lVar4 != 0)) {
        plVar5 = (long *)lift_icall((void *)(*plVar3 + 0x250), plVar3);
        lift_icall((void *)(*plVar5 + 0x298), plVar5,plVar3,iVar1 + -1);
      }
      lVar2 = lVar2 + 8;
      if (lVar2 == 0x40) break;
      plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x20 + lVar2));
    }
  }
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setOrder(0x3cc564UL, (void *)static_cast<void (*)(CHAR_DATA *, int)>(&FontCharManager_CHAR_DATA_setOrder));
