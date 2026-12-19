#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00950b10 @ 0x950b10

bool FUN_00950b10(int *param_1,int *param_2,int param_3) LIFT_C_LABEL("FUN_00950b10");
bool FUN_00950b10(int *param_1,int *param_2,int param_3)

{
  bool bVar1;
  
  bVar1 = false;
  if ((param_2[6] - param_3 <= param_1[6]) && (param_1[6] <= param_2[6] + param_3)) {
    if ((param_2[7] - param_3 <= param_1[7]) && (param_1[7] <= param_3 + param_2[7])) {
      if ((*param_2 - param_3 <= *param_1) && (*param_1 <= param_3 + *param_2)) {
        if ((param_2[1] - param_3 <= param_1[1]) && (param_1[1] <= param_3 + param_2[1])) {
          if ((param_2[2] - param_3 <= param_1[2]) && (param_1[2] <= param_3 + param_2[2])) {
            if ((param_2[3] - param_3 <= param_1[3]) && (param_1[3] <= param_3 + param_2[3])) {
              if ((param_2[4] - param_3 <= param_1[4]) && (param_1[4] <= param_3 + param_2[4])) {
                if (param_2[5] - param_3 <= param_1[5]) {
                  bVar1 = param_1[5] <= param_3 + param_2[5];
                }
              }
            }
          }
        }
      }
    }
  }
  return bVar1;
}


static lift_fn_register lift_reg_FUN_00950b10(0x850b10UL, (void *)static_cast<bool (*)(int *, int *, int)>(&FUN_00950b10));
