#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// set_reservation_sound_data @ 0x400dc0

/* fine_lib_Lib_CRISoundManager_set_reservation_sound_data(int, lift_string, int, int) */

void __thiscall
fine_lib_Lib_CRISoundManager_set_reservation_sound_data(Lib_CRISoundManager *self,undefined4 param_1,byte *param_3,undefined4 param_4,
          undefined4 param_5)

{
  ulong uVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)0x0;
  while ((*(int *)(((unsigned char *)self) + (long)(pbVar3 + 0x188)) != 0 ||
         (((unsigned char *)self)[(long)(pbVar3 + 0x170)] != (unsigned char)0x0))) {
    pbVar3 = (byte *)(pbVar3 + 0x48);
    if (pbVar3 == (byte *)0x5a0) {
      return;
    }
  }
  ((unsigned char *)self)[(long)(pbVar3 + 0x170)] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)self) + (long)(pbVar3 + 0x178)) = param_1;
  *(undefined4 *)(((unsigned char *)self) + (long)(pbVar3 + 0x17c)) = 0;
  *(undefined4 *)(((unsigned char *)self) + (long)(pbVar3 + 0x18c)) = param_4;
  if (param_3 + (-0x198 - (long)self) != pbVar3) {
    uVar1 = *(ulong *)(param_3 + 8);
    pbVar2 = (byte *)(*(byte **)(param_3 + 0x10));
    if ((*param_3 & 1) == 0) {
      pbVar2 = (byte *)(param_3 + 1);
      uVar1 = (ulong)(*param_3 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + (long)(pbVar3 + 0x198)),(char *)pbVar2,uVar1);
  }
  *(undefined4 *)(((unsigned char *)self) + (long)(pbVar3 + 400)) = param_5;
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_set_reservation_sound_data(0x300dc0UL, (void *)static_cast<void (*)(Lib_CRISoundManager *, undefined4, byte *, undefined4, undefined4)>(&fine_lib_Lib_CRISoundManager_set_reservation_sound_data));
