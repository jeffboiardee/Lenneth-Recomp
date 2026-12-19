#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// setParamString @ 0x4ab378

/* FLabel_setParamString(float, float, float, float, unsigned int, unsigned int, bool, unsigned
   int, bool, unsigned int, char const*, FLabel::S_FONT_DRAW_TYPE, FontCharManager::FONT_TYPE) */

void __thiscall
FLabel_setParamString(float param_1,float param_2,float param_3,float param_4,FLabel *self,int param_5,
          short param_7_00,byte param_7,int param_8,byte param_9,int param_10,char *param_11,
          unsigned char param_13,int param_14)

{
  char *__s;
  size_t sVar1;
  unsigned char FVar2;
  int iVar3;
  size_t __n;
  undefined8 *puVar4;
  FLabel *__s1;
  
  __s = (char *)("");
  if (param_11 != (char *)0x0) {
    __s = (char *)(param_11);
  }
  if ((((((*(float *)(((unsigned char *)self) + 0x58) == param_1) && (*(float *)(((unsigned char *)self) + 0x5c) == param_2)) &&
        (*(float *)(((unsigned char *)self) + 0x3c) == param_3)) &&
       ((*(float *)(((unsigned char *)self) + 0x40) == param_4 && (*(short *)(((unsigned char *)self) + 0x7c) == param_7_00)))) &&
      ((*(int *)(((unsigned char *)self) + 0x70) == param_5 &&
       ((((unsigned char *)self)[0x86] == (unsigned char)(param_7 & 1) && (*(int *)(((unsigned char *)self) + 0x74) == param_8)))))) &&
     ((((unsigned char *)self)[0x87] == (unsigned char)(param_9 & 1) && (*(int *)(((unsigned char *)self) + 0x78) == param_10)))) {
    __n = strlen(__s);
    FVar2 = ((unsigned char *)self)[0x18];
    sVar1 = (ulong)((byte)FVar2 >> 1);
    if (((byte)FVar2 & 1) != 0) {
      sVar1 = *(size_t *)(((unsigned char *)self) + 0x20);
    }
    if (__n == sVar1) {
      if (__n != 0) {
        if (__n == 0xffffffffffffffff) {
                    /* try { // try from 004ab5b4 to 004ab5b7 has its CatchHandler @ 004ab5b8 */
          FUN_003ea158("basic_string");
                    /* WARNING: Subroutine does not return */
                    /* catch(type#1 @ 00000000) { ... } // from try @ 004ab5b4 with catch @ 004ab5b8
                        */
          lift_unreachable();
        }
        __s1 = (FLabel *)(*(FLabel **)(((unsigned char *)self) + 0x28));
        if (((byte)FVar2 & 1) == 0) {
          __s1 = (FLabel *)(((unsigned char *)self) + 0x19);
        }
        iVar3 = memcmp(__s1,__s,__n);
        if (iVar3 != 0) goto LAB_004ab4ec;
      }
      if ((((unsigned char *)self)[0x88] == param_13) && (*(int *)(((unsigned char *)self) + 0x80) == param_14)) {
        return;
      }
    }
  }
LAB_004ab4ec:
  *(float *)(((unsigned char *)self) + 0x58) = param_1;
  *(float *)(((unsigned char *)self) + 0x5c) = param_2;
  *(float *)(((unsigned char *)self) + 0x3c) = param_3;
  *(float *)(((unsigned char *)self) + 0x40) = param_4;
  *(short *)(((unsigned char *)self) + 0x7c) = param_7_00;
  *(int *)(((unsigned char *)self) + 0x70) = param_5;
  *(int *)(((unsigned char *)self) + 0x74) = param_8;
  *(int *)(((unsigned char *)self) + 0x78) = param_10;
  *(int *)(((unsigned char *)self) + 0x80) = param_14;
  ((unsigned char *)self)[0x86] = (unsigned char)(param_7 & 1);
  ((unsigned char *)self)[0x87] = (unsigned char)(param_9 & 1);
  ((unsigned char *)self)[0x88] = param_13;
  puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_RIGHT_00bc0398, 0, 8);
  switch(param_13) {
  case (unsigned char)0x0:
    break;
  case (unsigned char)0x1:
    puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_RIGHT_00bc4a20, 0, 8);
    break;
  case (unsigned char)0x2:
    puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_RIGHT_00bbff28, 0, 8);
    break;
  case (unsigned char)0x3:
  case (unsigned char)0x6:
    puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
    break;
  case (unsigned char)0x4:
  case (unsigned char)0x7:
    puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_LEFT_00bc31a0, 0, 8);
    break;
  case (unsigned char)0x5:
  case (unsigned char)0x8:
    puVar4 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8);
    break;
  default:
    goto switchD_004ab544_default;
  }
  *(undefined8 *)(((unsigned char *)self) + 0x68) = *puVar4;
switchD_004ab544_default:
  FLabel_setStringFunc(self,__s);
  return;
}


static lift_fn_register lift_reg_FLabel_setParamString(0x3ab378UL, (void *)static_cast<void (*)(float, float, float, float, FLabel *, int, short, byte, int, byte, int, char *, unsigned char, int)>(&FLabel_setParamString));
