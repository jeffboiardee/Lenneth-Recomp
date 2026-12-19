#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// set_reservation_sound_data @ 0x400cdc

/* fine_lib_Lib_CRISoundManager_set_reservation_sound_data(int, int, int) */

void __thiscall
fine_lib_Lib_CRISoundManager_set_reservation_sound_data__0x400cdc(Lib_CRISoundManager *self,int param_1,int param_2,int param_3)

{
  long lVar1;
  
  lVar1 = 0;
  while ((*(int *)(((unsigned char *)self) + lVar1 + 0x188) != 0 || (((unsigned char *)self)[lVar1 + 0x170] != (unsigned char)0x0)))
  {
    lVar1 = lVar1 + 0x48;
    if (lVar1 == 0x5a0) {
      return;
    }
  }
  *(int *)(((unsigned char *)self) + lVar1 + 0x178) = param_1;
  *(int *)(((unsigned char *)self) + lVar1 + 0x17c) = param_2;
  ((unsigned char *)self)[lVar1 + 0x170] = (unsigned char)0x1;
  *(int *)(((unsigned char *)self) + lVar1 + 0x18c) = param_3;
  lift_string_assign((lift_string *)
         (((unsigned char *)self) + lVar1 + 0x198),"",0);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_set_reservation_sound_data(0x300cdcUL, (void *)static_cast<void (*)(Lib_CRISoundManager *, int, int, int)>(&fine_lib_Lib_CRISoundManager_set_reservation_sound_data__0x400cdc));
