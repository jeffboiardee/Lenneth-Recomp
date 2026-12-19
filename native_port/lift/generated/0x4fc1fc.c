#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChWidthF @ 0x4fc1fc

/* MessageAccess_getChWidthF(unsigned int, float, float, float, unsigned int, float*) */

float __thiscall
MessageAccess_getChWidthF(MessageAccess *self,uint param_1,float param_2,float param_3,float param_4,uint param_5,
          float *param_6)

{
  ushort uVar1;
  long lVar2;
  ChFontTable *this_00;
  undefined1 extraout_b0;
  undefined1 uVar3;
  undefined1 extraout_var;
  undefined1 uVar4;
  undefined2 extraout_var_00;
  undefined2 uVar5;
  float fVar6;
  float fVar7;
  
  if (param_4 == 255.0) {
    param_4 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x25]);
  }
  if (param_3 == -128.0) {
    param_3 = *(float *)(((unsigned char *)self) + 0x20);
  }
  fVar6 = 0.0;
  if ((param_1 >> 0x18 < 0xff) && (lVar2 = (decltype(lVar2))FontCharResource_getChFontTableInfo(0), lVar2 != 0)) {
    this_00 = (ChFontTable *)FontCharResource_searchChFontTable(param_1,0);
    if (this_00 == (ChFontTable *)0x0) {
      uVar1 = *(ushort *)(lVar2 + 0x10);
      if (uVar1 == 0) {
        uVar1 = *(ushort *)(lVar2 + 0xc);
      }
      fVar7 = (float)uVar1;
    }
    else {
      uVar1 = *(ushort *)(lVar2 + 0x10);
      if (uVar1 == 0) {
        uVar1 = *(ushort *)(lVar2 + 0xc);
      }
      fVar7 = (float)NEON_ucvtf((uint)*(ushort *)(((unsigned char *)this_00) + 0xc));
      FontCharResource_ChFontTable_addWidthPreEx(this_00,param_5,(float)uVar1,true);
      fVar6 = (float)CONCAT22(extraout_var_00,CONCAT11(extraout_var,extraout_b0));
    }
  }
  else {
    fVar7 = 0.0;
  }
  fVar7 = (param_4 * (fVar6 + fVar7 * param_2 + 2.5)) / 41.0;
  if (param_6 != (float *)0x0) {
    *param_6 = (param_4 * fVar6) / 41.0;
  }
  fVar6 = fVar7 * 0.36;
  uVar3 = (decltype(uVar3))SUB41(fVar6,0);
  uVar4 = (char)((uint)fVar6 >> 8);
  uVar5 = (short)((uint)fVar6 >> 0x10);
  if (param_1 != 0x20) {
    uVar3 = (decltype(uVar3))SUB41(fVar7,0);
    uVar4 = (char)((uint)fVar7 >> 8);
    uVar5 = (short)((uint)fVar7 >> 0x10);
  }
  return param_3 + (float)CONCAT22(uVar5,CONCAT11(uVar4,uVar3));
}


static lift_fn_register lift_reg_MessageAccess_getChWidthF(0x3fc1fcUL, (void *)static_cast<float (*)(MessageAccess *, uint, float, float, float, uint, float *)>(&MessageAccess_getChWidthF));
