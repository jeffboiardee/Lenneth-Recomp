#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getExPreOfsX @ 0x4cd8ac

/* FontCharManager_CHAR_DATA_getExPreOfsX(unsigned int, bool) const */

float __thiscall FontCharManager_CHAR_DATA_getExPreOfsX(CHAR_DATA *self,uint param_1,bool param_2)

{
  ushort uVar1;
  ulong uVar2;
  long lVar3;
  float fVar4;
  
  uVar2 = FontCharResource_isFontTypeGenTool(*(uint *)(((unsigned char *)self) + 0xb4));
  fVar4 = 0.0;
  if (((uVar2 & 1) != 0) && (*(long *)self != 0)) {
    lVar3 = FontCharResource_getChFontTableInfo(*(uint *)(((unsigned char *)self) + 0xb4));
    uVar1 = *(ushort *)(lVar3 + 0x10);
    if (uVar1 == 0) {
      uVar1 = *(ushort *)(lVar3 + 0xc);
    }
    fVar4 = (float)FontCharResource_ChFontTable_addWidthPreEx(*(ChFontTable **)self,param_1,(float)uVar1,param_2);
    fVar4 = fVar4 * *(float *)(((unsigned char *)self) + 0x68);
  }
  return fVar4;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_getExPreOfsX(0x3cd8acUL, (void *)static_cast<float (*)(CHAR_DATA *, uint, bool)>(&FontCharManager_CHAR_DATA_getExPreOfsX));
