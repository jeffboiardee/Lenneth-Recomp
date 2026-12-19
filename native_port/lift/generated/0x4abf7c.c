#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadowColor @ 0x4abf7c

/* FLabel_setShadowColor(int, int, int) */

void __thiscall FLabel_setShadowColor(FLabel *self,int param_1,int param_2,int param_3)

{
  uint uVar1;
  CHAR_DATA *this_00;
  undefined8 *puVar2;
  undefined8 *puVar3;
  ulong uVar4;
  
  uVar1 = (param_2 & 0xffU) << 8 | param_1 << 0x10 | param_3 & 0xffU | 0xff000000;
  if (*(uint *)(((unsigned char *)self) + 0x74) != uVar1) {
    puVar2 = (undefined8 *)(*(undefined8 **)self);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
    *(uint *)(((unsigned char *)self) + 0x74) = uVar1;
    if (puVar3 != puVar2) {
      uVar4 = 0;
      this_00 = (CHAR_DATA *)*puVar2;
      while( true ) {
        if (this_00 != (CHAR_DATA *)0x0) {
          FontCharManager_CHAR_DATA_setShadowARGB(this_00,uVar1);
          puVar2 = (undefined8 *)(*(undefined8 **)self);
          puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
        }
        uVar4 = uVar4 + 1;
        if ((ulong)((long)puVar3 - (long)puVar2 >> 3) <= uVar4) break;
        this_00 = (CHAR_DATA *)puVar2[uVar4];
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setShadowColor(0x3abf7cUL, (void *)static_cast<void (*)(FLabel *, int, int, int)>(&FLabel_setShadowColor));
