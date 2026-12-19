#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDrawTypeFunc @ 0x4abd00

/* FLabel_setDrawTypeFunc(FLabel::S_FONT_DRAW_TYPE, bool) */

void __thiscall FLabel_setDrawTypeFunc(FLabel *self,unsigned char param_2,uint param_3)

{
  CHAR_DATA *this_00;
  undefined8 *puVar1;
  undefined8 *puVar2;
  ulong uVar3;
  
  if (((param_3 & 1) == 0) && (((unsigned char *)self)[0x88] == param_2)) {
    return;
  }
  ((unsigned char *)self)[0x88] = param_2;
  puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_RIGHT_00bc0398, 0, 8);
  switch(param_2) {
  case (unsigned char)0x0:
    break;
  case (unsigned char)0x1:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_RIGHT_00bc4a20, 0, 8);
    break;
  case (unsigned char)0x2:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_RIGHT_00bbff28, 0, 8);
    break;
  case (unsigned char)0x3:
  case (unsigned char)0x6:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
    break;
  case (unsigned char)0x4:
  case (unsigned char)0x7:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_LEFT_00bc31a0, 0, 8);
    break;
  case (unsigned char)0x5:
  case (unsigned char)0x8:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8);
    break;
  default:
    goto switchD_004abd68_default;
  }
  *(undefined8 *)(((unsigned char *)self) + 0x68) = *puVar1;
switchD_004abd68_default:
  puVar1 = (undefined8 *)(*(undefined8 **)self);
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  if (puVar2 != puVar1) {
    uVar3 = 0;
    this_00 = (CHAR_DATA *)*puVar1;
    while( true ) {
      if (this_00 != (CHAR_DATA *)0x0) {
        FontCharManager_CHAR_DATA_setAnchor(this_00,((unsigned char *)self) + 0x68);
        puVar1 = (undefined8 *)(*(undefined8 **)self);
        puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
      }
      uVar3 = uVar3 + 1;
      if ((ulong)((long)puVar2 - (long)puVar1 >> 3) <= uVar3) break;
      this_00 = (CHAR_DATA *)puVar1[uVar3];
    }
  }
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),*(float *)(((unsigned char *)self) + 0x5c),true);
  return;
}


static lift_fn_register lift_reg_FLabel_setDrawTypeFunc(0x3abd00UL, (void *)static_cast<void (*)(FLabel *, unsigned char, uint)>(&FLabel_setDrawTypeFunc));
