#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x858794

/* cocos2d_Value_clear() */

void __thiscall cocos2d_Value_clear(Value *self)

{
  undefined8 *puVar1;
  byte *pbVar2;
  Value *this_00;
  Value *pVVar3;
  void *pvVar4;
  
  switch(*(undefined4 *)(((unsigned char *)self) + 8)) {
  case 1:
  case 6:
    lift_value_set_scalar(self, (long)(0x0));
    goto switchD_008587cc_default;
  case 2:
  case 3:
  case 4:
    *(undefined4 *)self = 0;
    goto switchD_008587cc_default;
  case 5:
    break;
  case 7:
    pbVar2 = (byte *)(*(byte **)self);
    if (pbVar2 != (byte *)0x0) {
      if ((*pbVar2 & 1) == 0) goto LAB_008588b4;
      pVVar3 = (Value *)(*(Value **)(pbVar2 + 0x10));
LAB_008588b0:
      lift_delete(pVVar3);
LAB_008588b4:
      lift_delete(pbVar2);
    }
    break;
  case 8:
    pbVar2 = (byte *)(*(byte **)self);
    if (pbVar2 != (byte *)0x0) {
      pVVar3 = (Value *)(*(Value **)pbVar2);
      if (pVVar3 != (Value *)0x0) {
        this_00 = (Value *)(*(Value **)(pbVar2 + 8));
        if (this_00 == pVVar3) {
          *(Value **)(pbVar2 + 8) = pVVar3;
        }
        else {
          do {
            this_00 = (Value *)(((unsigned char *)this_00) + -0x10);
            cocos2d_Value_clear(this_00);
          } while (pVVar3 != this_00);
          *(Value **)(pbVar2 + 8) = pVVar3;
          pVVar3 = (Value *)(*(Value **)pbVar2);
        }
        goto LAB_008588b0;
      }
      goto LAB_008588b4;
    }
    break;
  case 9:
    pbVar2 = (byte *)(*(byte **)self);
    if (pbVar2 != (byte *)0x0) {
      puVar1 = (undefined8 *)(*(void **)(pbVar2 + 0x10));
      while (puVar1 != (void *)0x0) {
        pvVar4 = (void *)*puVar1;
        cocos2d_Value_clear((Value *)(puVar1 + 5));
        if ((*(byte *)(puVar1 + 2) & 1) != 0) {
          lift_delete((void *)puVar1[4]);
        }
        lift_delete(puVar1);
        puVar1 = (undefined8 *)(pvVar4);
      }
LAB_008588a4:
      pbVar2[0] = 0;
      pbVar2[1] = 0;
      pbVar2[2] = 0;
      pbVar2[3] = 0;
      pbVar2[4] = 0;
      pbVar2[5] = 0;
      pbVar2[6] = 0;
      pbVar2[7] = 0;
      pVVar3 = (Value *)(*(Value **)pbVar2);
      if (*(Value **)pbVar2 != (Value *)0x0) goto LAB_008588b0;
      goto LAB_008588b4;
    }
    break;
  case 10:
    pbVar2 = (byte *)(*(byte **)self);
    if (pbVar2 != (byte *)0x0) {
      puVar1 = (undefined8 *)(*(void **)(pbVar2 + 0x10));
      while (puVar1 != (void *)0x0) {
        pvVar4 = (void *)*puVar1;
        cocos2d_Value_clear((Value *)(puVar1 + 3));
        lift_delete(puVar1);
        puVar1 = (undefined8 *)(pvVar4);
      }
      goto LAB_008588a4;
    }
    break;
  default:
    goto switchD_008587cc_default;
  }
  *(undefined8 *)self = 0;
switchD_008587cc_default:
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Value_clear(0x758794UL, (void *)static_cast<void (*)(Value *)>(&cocos2d_Value_clear));
