#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// asBool @ 0x859634

/* cocos2d_Value_asBool() const */

bool __thiscall cocos2d_Value_asBool(Value *self)

{
  ulong uVar1;
  byte bVar2;
  bool bVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  
  switch(*(undefined4 *)(((unsigned char *)self) + 8)) {
  case 1:
  case 6:
    bVar3 = lift_value_is_zero(self);
    break;
  case 2:
  case 3:
    bVar3 = *(int *)self == 0;
    break;
  case 4:
    bVar3 = *(float *)self == 0.0;
    break;
  case 5:
    bVar3 = *(double *)self == 0.0;
    break;
  case 7:
    pbVar5 = (byte *)(*(byte **)self);
    bVar2 = *pbVar5;
    uVar1 = (ulong)(bVar2 >> 1);
    if ((bVar2 & 1) != 0) {
      uVar1 = *(ulong *)(pbVar5 + 8);
    }
    if (uVar1 == 5) {
      pbVar6 = (byte *)(*(byte **)(pbVar5 + 0x10));
      if ((bVar2 & 1) == 0) {
        pbVar6 = (byte *)(pbVar5 + 1);
      }
      iVar4 = memcmp(pbVar6,"false",5);
      bVar3 = iVar4 == 0;
    }
    else {
      if (uVar1 != 1) {
        return true;
      }
      pbVar6 = (byte *)(*(byte **)(pbVar5 + 0x10));
      if ((bVar2 & 1) == 0) {
        pbVar6 = (byte *)(pbVar5 + 1);
      }
      bVar3 = *pbVar6 == 0x30;
    }
    break;
  default:
    return false;
  }
  return !bVar3;
}


static lift_fn_register lift_reg_cocos2d_Value_asBool(0x759634UL, (void *)static_cast<bool (*)(Value *)>(&cocos2d_Value_asBool));
