#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleAllFree @ 0x6ec420

/* Title_TitleAllFree() */

void __thiscall Title_TitleAllFree(Title *self)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_pPrimHead_00bc2d78, 0, 8);
  free(*(void **)lift_load(&PTR_pPrimHead_00bc2d78, 0, 8));
  puVar2 = (decltype(puVar2))lift_load(&PTR_pNewTitle_00bc2da0, 0, 8);
  *(undefined8 *)puVar1 = 0;
  free(*(void **)puVar2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_pMessageHead_00bc1518, 0, 8);
  *(undefined8 *)puVar2 = 0;
  free(*(void **)puVar1);
  puVar2 = (decltype(puVar2))lift_load(&PTR_pRealSE_00bc1f58, 0, 8);
  *(undefined8 *)puVar1 = 0;
  free(*(void **)puVar2);
  *(undefined8 *)puVar2 = 0;
  puVar3 = (undefined8 *)Title_SearchActionBuffer((_func_void_ACTIONDATA_ptr *)lift_load(&PTR_TitleOut_00bc5e18, 0, 8));
  if (puVar3 != (undefined8 *)0x0) {
    *puVar3 = (undefined8)(0);
    free((void *)puVar3[2]);
    puVar3[2] = (undefined8)(0);
    free((void *)puVar3[3]);
    puVar3[3] = (undefined8)(0);
    free((void *)puVar3[5]);
    puVar3[5] = (undefined8)(0);
    free((void *)puVar3[6]);
    puVar3[6] = (undefined8)(0);
  }
  return;
}


static lift_fn_register lift_reg_Title_TitleAllFree(0x5ec420UL, (void *)static_cast<void (*)(Title *)>(&Title_TitleAllFree));
