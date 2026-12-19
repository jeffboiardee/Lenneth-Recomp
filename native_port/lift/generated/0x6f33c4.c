#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTextureDataForText @ 0x6f33c4

/* cocos2d_Device_getTextureDataForText(char const*, cocos2d::FontDefinition const&,
   cocos2d::Device::TextAlign, int&, int&, bool&) */

void __thiscall
cocos2d_Device_getTextureDataForText(Data *param_1_00,Device *self,long param_1,undefined4 param_4,int *param_5,int *param_6,
          undefined1 *param_7)

{
  int iVar1;
  ulong uVar2;
  
  cocos2d_Data_Data(param_1_00);
  if (((DAT_00d53c40 & 1) == 0) && (iVar1 = __cxa_guard_acquire(&DAT_00d53c40), iVar1 != 0)) {
    *(uint64_t *)&DAT_00d53c30 = (uint64_t)(0);
    *(uint64_t *)&DAT_00d53c38 = (uint64_t)((uchar *)0x0);
    __cxa_guard_release(&DAT_00d53c40);
  }
  uVar2 = (decltype(uVar2))cocos2d_BitmapDC_getBitmapFromJavaShadowStroke((BitmapDC *)&DAT_00d53c30,self,(int)*(float *)(param_1 + 0x24),
                     (int)*(float *)(param_1 + 0x28),param_4,param_1);
  if ((uVar2 & 1) != 0) {
    *param_5 = *(int *)(*(int32_t *)&DAT_00d53c30);
    iVar1 = (decltype(iVar1))lift_load(&DAT_00d53c30, 4, 4);
    *param_6 = lift_load(&DAT_00d53c30, 4, 4);
    cocos2d_Data_fastSet(param_1_00,lift_load_arg(&DAT_00d53c38),(long)(iVar1 * *param_5 * 4));
    *param_7 = 1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Device_getTextureDataForText(0x5f33c4UL, (void *)static_cast<void (*)(Data *, Device *, long, undefined4, int *, int *, undefined1 *)>(&cocos2d_Device_getTextureDataForText));
