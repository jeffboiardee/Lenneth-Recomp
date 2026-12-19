#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// calcStringWidth @ 0x4ac580

/* FLabel_calcStringWidth() */

float __thiscall FLabel_calcStringWidth(FLabel *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  uint uVar3;
  CHAR_DATA *this_00;
  ulong uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  fVar5 = *(float *)(((unsigned char *)self) + 0x50);
  fVar8 = *(float *)(((unsigned char *)self) + 0x48);
  puVar1 = (undefined8 *)(*(undefined8 **)self);
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  fVar10 = 0.0;
  fVar9 = 0.0;
  if (puVar2 != puVar1) {
    uVar4 = 0;
    uVar3 = 0;
    fVar9 = 0.0;
    fVar10 = 0.0;
    this_00 = (CHAR_DATA *)*puVar1;
    while( true ) {
      if (this_00 != (CHAR_DATA *)0x0) {
        if (*(int *)(((unsigned char *)this_00) + 0x60) == 10) {
          uVar3 = 0;
          if (fVar9 <= fVar10) {
            fVar9 = fVar10;
          }
          fVar10 = fVar9;
          fVar9 = 0.0;
        }
        else {
          fVar6 = (float)FontCharManager_CHAR_DATA_getExW(this_00);
          if (((unsigned char *)self)[0x84] != (unsigned char)0x0) {
            fVar7 = (float)FontCharManager_CHAR_DATA_getExPreOfsX(this_00,uVar3,((unsigned char *)self)[0x84] == (unsigned char)0x2);
            fVar6 = fVar6 + fVar7;
          }
          uVar3 = *(uint *)(((unsigned char *)this_00) + 0x60);
          puVar1 = (undefined8 *)(*(undefined8 **)self);
          puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
          fVar9 = fVar9 + fVar6 + fVar5 * fVar8 * *(float *)(((unsigned char *)self) + 0x44);
        }
      }
      uVar4 = uVar4 + 1;
      if ((ulong)((long)puVar2 - (long)puVar1 >> 3) <= uVar4) break;
      this_00 = (CHAR_DATA *)puVar1[uVar4];
    }
  }
  if (fVar9 <= fVar10) {
    fVar9 = fVar10;
  }
  return fVar9 - fVar5 * fVar8 * *(float *)(((unsigned char *)self) + 0x44);
}


static lift_fn_register lift_reg_FLabel_calcStringWidth(0x3ac580UL, (void *)static_cast<float (*)(FLabel *)>(&FLabel_calcStringWidth));
