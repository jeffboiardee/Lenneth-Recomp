#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// uncompress @ 0x9bf6f4

ulong lift_c_uncompress(undefined8 param_1,ulong *param_2,undefined8 param_3,ulong param_4) LIFT_C_LABEL("uncompress");
ulong lift_c_uncompress(undefined8 param_1,ulong *param_2,undefined8 param_3,ulong param_4)

{
  uint uVar1;
  ulong uVar2;
  undefined8 local_70;
  int local_68;
  undefined8 local_58;
  undefined4 local_50;
  ulong local_48;
  undefined8 local_30;
  undefined8 local_28;
  
  local_68 = (int)param_4;
  if (param_4 == (param_4 & 0xffffffff)) {
    uVar2 = *param_2;
    local_50 = (undefined4)uVar2;
    if (uVar2 == (uVar2 & 0xffffffff)) {
      local_30 = 0;
      local_28 = 0;
      local_70 = param_3;
      local_58 = param_1;
      uVar2 = (decltype(uVar2))inflateInit_(&local_70,"1.2.8",0x70);
      if ((int)uVar2 == 0) {
        uVar1 = (decltype(uVar1))inflate(&local_70,4);
        uVar2 = (ulong)uVar1;
        if (uVar1 == 1) {
          *param_2 = local_48;
          uVar2 = (decltype(uVar2))inflateEnd(&local_70);
        }
        else {
          inflateEnd(&local_70);
          if (uVar1 == 2) {
            uVar2 = 0xfffffffd;
          }
          else if (uVar1 == 0xfffffffb) {
            uVar1 = 0xfffffffb;
            if (local_68 == 0) {
              uVar1 = 0xfffffffd;
            }
            uVar2 = (ulong)uVar1;
          }
        }
      }
      return uVar2;
    }
  }
  return 0xfffffffb;
}

static lift_fn_register lift_reg_lift_c_uncompress_8bf6f4(0x8bf6f4UL, (void *)static_cast<ulong (*)(undefined8, ulong *, undefined8, ulong)>(&lift_c_uncompress));
