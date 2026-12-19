#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0087f2ec @ 0x87f2ec

uint FUN_0087f2ec(RenderCommand **param_1,RenderCommand **param_2,RenderCommand **param_3,
                 RenderCommand **param_4,undefined8 *param_5,
                 _func_bool_RenderCommand_ptr_RenderCommand_ptr *param_6) LIFT_C_LABEL("FUN_0087f2ec");
uint FUN_0087f2ec(RenderCommand **param_1,RenderCommand **param_2,RenderCommand **param_3,
                 RenderCommand **param_4,undefined8 *param_5,
                 _func_bool_RenderCommand_ptr_RenderCommand_ptr *param_6)

{
  uint uVar1;
  ulong uVar2;
  RenderCommand *pRVar3;
  
  uVar1 = std::
          __sort4<bool(*&)(cocos2d::RenderCommand*,cocos2d::RenderCommand*),cocos2d::RenderCommand**>
                    (param_1,param_2,param_3,param_4,param_6);
  uVar2 = lift_icall((void *)(param_6), *param_5,*param_4);
  if ((uVar2 & 1) != 0) {
    pRVar3 = (RenderCommand *)(*param_4);
    *param_4 = (RenderCommand *)*param_5;
    *param_5 = (undefined8)(pRVar3);
    uVar2 = lift_icall((void *)(param_6), *param_4,*param_3);
    if ((uVar2 & 1) == 0) {
      uVar1 = uVar1 + 1;
    }
    else {
      pRVar3 = (RenderCommand *)(*param_3);
      *param_3 = *param_4;
      *param_4 = pRVar3;
      uVar2 = lift_icall((void *)(param_6), *param_3,*param_2);
      if ((uVar2 & 1) == 0) {
        uVar1 = uVar1 + 2;
      }
      else {
        pRVar3 = (RenderCommand *)(*param_2);
        *param_2 = *param_3;
        *param_3 = pRVar3;
        uVar2 = lift_icall((void *)(param_6), *param_2,*param_1);
        if ((uVar2 & 1) == 0) {
          uVar1 = uVar1 + 3;
        }
        else {
          pRVar3 = (RenderCommand *)(*param_1);
          uVar1 = uVar1 + 4;
          *param_1 = *param_2;
          *param_2 = pRVar3;
        }
      }
    }
  }
  return uVar1;
}


static lift_fn_register lift_reg_FUN_0087f2ec(0x77f2ecUL, (void *)static_cast<uint (*)(RenderCommand **, RenderCommand **, RenderCommand **, RenderCommand **, undefined8 *, _func_bool_RenderCommand_ptr_RenderCommand_ptr *)>(&FUN_0087f2ec));
