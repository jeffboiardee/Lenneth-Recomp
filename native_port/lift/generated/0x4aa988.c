#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FLabel @ 0x4aa988

/* FLabel_dtor() */

void __thiscall FLabel_dtor(FLabel *self)

{
  void *pvVar1;
  FontCharManager *this_00;
  ulong uVar2;
  
  pvVar1 = *(void **)self;
  if (*(void **)(((unsigned char *)self) + 8) != pvVar1) {
    uVar2 = 0;
    do {
                    /* try { // try from 004aa9ac to 004aa9bb has its CatchHandler @ 004aaa14 */
      this_00 = (FontCharManager *)FontCharManager_getInstance();
      FontCharManager_deleteData(this_00,*(CHAR_DATA **)(*(long *)((unsigned char *)self) + uVar2 * 8));
      *(undefined8 *)(*(long *)((unsigned char *)self) + uVar2 * 8) = 0;
      pvVar1 = *(void **)self;
      uVar2 = uVar2 + 1;
    } while (uVar2 < (ulong)(*(long *)(((unsigned char *)self) + 8) - (long)pvVar1 >> 3));
    if (*(long *)(((unsigned char *)self) + 8) - (long)pvVar1 != 0) {
      *(void **)(((unsigned char *)self) + 8) = pvVar1;
    }
  }
  if ((((unsigned char *)self)[0x18] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x28));
    pvVar1 = *(void **)self;
  }
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 8) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_FLabel_dtor(0x3aa988UL, (void *)static_cast<void (*)(FLabel *)>(&FLabel_dtor));
