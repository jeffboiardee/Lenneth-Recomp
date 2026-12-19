#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long _JNIEnv_CallStaticIntMethod(...);
// isBatteyCharge @ 0x3f13b8

/* fine_lib_Lib_DeviceSystem_isBatteyCharge() */

unsigned long fine_lib_Lib_DeviceSystem_isBatteyCharge(void)

{
  long lVar1;
  bool bVar2;
  int iVar3;
  ulong uVar4;
  _jclass *local_40;
  _jmethodID *p_Stack_38;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  uVar4 = (decltype(uVar4))cocos2d_JniHelper_getStaticMethodInfo((JniMethodInfo_ *)&local_40,"org/cocos2dx/cpp/AppActivity","getIsBatteryChage",
                     "()I");
  if ((uVar4 & 1) == 0) {
    bVar2 = false;
  }
  else {
    iVar3 = _JNIEnv_CallStaticIntMethod(local_40,p_Stack_38,local_30);
    lift_icall((void *)(*(long *)((unsigned char *)local_40) + 0xb8), local_40,p_Stack_38);
    bVar2 = iVar3 != 0;
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar2;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_isBatteyCharge(0x2f13b8UL, (void *)static_cast<unsigned long (*)()>(&fine_lib_Lib_DeviceSystem_isBatteyCharge));
