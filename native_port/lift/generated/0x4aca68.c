#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUnuse @ 0x4aca68

/* FLabel_setUnuse(bool) */

void __thiscall FLabel_setUnuse(FLabel *self,bool param_1)

{
  CHAR_DATA *this_00;
  ulong uVar1;
  
  if (*(undefined8 **)(((unsigned char *)self) + 8) != *(undefined8 **)self) {
    uVar1 = 0;
    this_00 = (CHAR_DATA *)**(undefined8 **)self;
    while( true ) {
      if ((this_00 != (CHAR_DATA *)0x0) &&
         (FontCharManager_CHAR_DATA_setVisible(this_00,false), param_1)) {
        FontCharManager_CHAR_DATA_setUnuse(this_00);
      }
      uVar1 = uVar1 + 1;
      if ((ulong)(*(long *)(((unsigned char *)self) + 8) - *(long *)self >> 3) <= uVar1) break;
      this_00 = (CHAR_DATA *)(*(CHAR_DATA **)(*(long *)((unsigned char *)self) + uVar1 * 8));
    }
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setUnuse(0x3aca68UL, (void *)static_cast<void (*)(FLabel *, bool)>(&FLabel_setUnuse));
