#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long _JNIEnv_CallStaticIntMethod(...);
// isCloudAble @ 0x3f11f8

/* fine_lib_Lib_DeviceSystem_isCloudAble() */

unsigned long fine_lib_Lib_DeviceSystem_isCloudAble(void)

{
  long lVar1;
  bool bVar2;
  int iVar3;
  ulong uVar4;
  _jclass *local_50;
  _jmethodID *p_Stack_48;
  undefined8 local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  uVar4 = (decltype(uVar4))cocos2d_JniHelper_getStaticMethodInfo((JniMethodInfo_ *)&local_50,"org/cocos2dx/cpp/AppActivity",
                     "isGooglePlayGameSignConnect","()I");
  if ((uVar4 & 1) == 0) {
    bVar2 = false;
  }
  else {
    iVar3 = _JNIEnv_CallStaticIntMethod(local_50,p_Stack_48,local_40);
    lift_icall((void *)(*(long *)((unsigned char *)local_50) + 0xb8), local_50,p_Stack_48);
    if ((void *)lift_load(&DAT_00c1e3b0, 0, 8) != (void *)0x0) {
      free(lift_load_arg(&DAT_00c1e3b0));
    }
    bVar2 = iVar3 == 2;
    *(uint64_t *)&DAT_00c1e3b0 = (uint64_t)((void *)0x0);
    *(uint32_t *)&DAT_00c1e3b8 = (uint32_t)(0);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar2;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_isCloudAble(0x2f11f8UL, (void *)static_cast<unsigned long (*)()>(&fine_lib_Lib_DeviceSystem_isCloudAble));
