#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long _JNIEnv_CallObjectMethod(...);
struct _JavaVM;
// _getClassID @ 0x6f6c48

/* _getClassID(char const*) */

long _getClassID(char *param_1)

{
  _jobject *p_Var1;
  undefined8 uVar2;
  long lVar3;
  
  if (param_1 == (char *)0x0) {
    lVar3 = 0;
  }
  else {
    p_Var1 = (_jobject *)(pthread_getspecific(lift_load_arg(&DAT_00d53d60)));
    if (p_Var1 == (_jobject *)0x0) {
      p_Var1 = (_jobject *)cocos2d_JniHelper_cacheEnv(*(_JavaVM **)lift_load(&PTR__psJavaVM_00bc0d70, 0, 8));
    }
    uVar2 = lift_icall((void *)(*(long *)((unsigned char *)p_Var1) + 0x538), p_Var1,param_1);
    lVar3 = (decltype(lVar3))_JNIEnv_CallObjectMethod(p_Var1,*(_jmethodID **)lift_load(&PTR_classloader_00bc1700, 0, 8),
                       *(undefined8 *)lift_load(&PTR_loadclassMethod_methodID_00bc4a50, 0, 8),uVar2);
    if (lVar3 == 0) {
      __android_log_print(6,"JniHelper","Classloader failed to find class of %s",param_1);
      lift_icall((void *)(*(long *)((unsigned char *)p_Var1) + 0x88), p_Var1);
    }
    lift_icall((void *)(*(long *)((unsigned char *)p_Var1) + 0xb8), p_Var1,uVar2);
  }
  return lVar3;
}


static lift_fn_register lift_reg__getClassID(0x5f6c48UL, (void *)static_cast<long (*)(char *)>(&_getClassID));
