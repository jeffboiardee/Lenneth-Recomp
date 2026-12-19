#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAlphaFunc @ 0x4ac42c

/* FLabel_setAlphaFunc(int, bool) */

void __thiscall FLabel_setAlphaFunc(FLabel *self,int param_1,bool param_2)

{
  CHAR_DATA *this_00;
  undefined8 *puVar1;
  undefined8 *puVar2;
  ulong uVar3;
  
  if ((param_2) || (*(short *)(((unsigned char *)self) + 0x7c) != param_1)) {
    puVar1 = (undefined8 *)(*(undefined8 **)self);
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
    if (puVar2 != puVar1) {
      uVar3 = 0;
      this_00 = (CHAR_DATA *)*puVar1;
      while( true ) {
        if (this_00 != (CHAR_DATA *)0x0) {
          FontCharManager_CHAR_DATA_setOpacity(this_00,param_1);
          puVar1 = (undefined8 *)(*(undefined8 **)self);
          puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
        }
        uVar3 = uVar3 + 1;
        if ((ulong)((long)puVar2 - (long)puVar1 >> 3) <= uVar3) break;
        this_00 = (CHAR_DATA *)puVar1[uVar3];
      }
    }
    *(short *)(((unsigned char *)self) + 0x7c) = (short)param_1;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setAlphaFunc(0x3ac42cUL, (void *)static_cast<void (*)(FLabel *, int, bool)>(&FLabel_setAlphaFunc));
