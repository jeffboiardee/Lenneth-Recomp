#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long _JNIEnv_CallStaticVoidMethod(...);
// appTerminate @ 0x3ef894

/* fine_lib_AndroidManager_appTerminate() */

extern "C" void fine_lib_AndroidManager_appTerminate(void)

{
  long lVar1;
  ulong uVar2;
  _jclass *local_40;
  _jmethodID *p_Stack_38;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  uVar2 = (decltype(uVar2))cocos2d_JniHelper_getStaticMethodInfo((JniMethodInfo_ *)&local_40,"org/cocos2dx/cpp/AppActivity","appTerminate","()V"
                    );
  if ((uVar2 & 1) != 0) {
    _JNIEnv_CallStaticVoidMethod(local_40,p_Stack_38,local_30);
    lift_icall((void *)(*(long *)((unsigned char *)local_40) + 0xb8), local_40,p_Stack_38);
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_AndroidManager_appTerminate(0x2ef894UL, (void *)static_cast<void (*)()>(&fine_lib_AndroidManager_appTerminate));
