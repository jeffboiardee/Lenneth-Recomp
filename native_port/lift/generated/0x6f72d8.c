#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
struct _JavaVM;
// getStaticMethodInfo @ 0x6f72d8

/* cocos2d_JniHelper_getStaticMethodInfo(cocos2d::JniMethodInfo_&, char const*, char const*, char
   const*) */

undefined8
cocos2d_JniHelper_getStaticMethodInfo(JniMethodInfo_ *param_1,char *param_2,char *param_3,char *param_4)

{
  long *plVar1;
  long lVar2;
  long lVar3;
  char *pcVar4;
  
  if (param_2 == (char *)0x0) {
    return 0;
  }
  if (param_3 == (char *)0x0) {
    return 0;
  }
  if (param_4 == (char *)0x0) {
    return 0;
  }
  plVar1 = (long *)(pthread_getspecific(lift_load_arg(&DAT_00d53d60)));
  if (plVar1 == (long *)0x0) {
    plVar1 = (long *)cocos2d_JniHelper_cacheEnv(*(_JavaVM **)lift_load(&PTR__psJavaVM_00bc0d70, 0, 8));
  }
  if (plVar1 == (long *)0x0) {
    __android_log_print(6,"JniHelper","Failed to get JNIEnv");
  }
  else {
    lVar2 = (decltype(lVar2))_getClassID(param_2);
    if (lVar2 == 0) {
      pcVar4 = (char *)("Failed to find class %s");
      param_3 = param_2;
    }
    else {
      lVar3 = lift_icall((void *)(*plVar1 + 0x388), plVar1,lVar2,param_3,param_4);
      if (lVar3 != 0) {
        *(long *)(((unsigned char *)param_1) + 0x10) = lVar3;
        *(long **)param_1 = plVar1;
        *(long *)(((unsigned char *)param_1) + 8) = lVar2;
        return 1;
      }
      pcVar4 = (char *)("Failed to find static method id of %s");
    }
    __android_log_print(6,"JniHelper",pcVar4,param_3);
    lift_icall((void *)(*plVar1 + 0x88), plVar1);
  }
  return 0;
}


static lift_fn_register lift_reg_cocos2d_JniHelper_getStaticMethodInfo(0x5f72d8UL, (void *)static_cast<undefined8 (*)(JniMethodInfo_ *, char *, char *, char *)>(&cocos2d_JniHelper_getStaticMethodInfo));
