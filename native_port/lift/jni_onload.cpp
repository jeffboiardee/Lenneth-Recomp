// Hand port of JNI_OnLoad and the cocos_android_app_init chain from libMyGame.so. The lifted
// versions did not compile: JNIEnv/JavaVM were unknown types, AppDelegate was incomplete, and the
// vtable slots were not recovered. Only the layout Ghidra recovered is kept: AppDelegate is 0x10
// bytes, with a field at offset 8, and Application::sm_pSharedApplication points at the instance.
// The original vtable pointers are not reproduced, so these classes have no virtual methods yet.

#include <android/log.h>
#include <jni.h>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

void cocos2d_JniHelper_setJavaVM(JavaVM* vm);
void* cocos2d_JniHelper_getEnv();

// AppDelegate's vtable from _ZTV11AppDelegate (0xa784e8), as guest vaddrs in slot order. lift_icall
// resolves each slot as a guest vaddr, so this table holds vaddrs rather than host function pointers.
// Slot 2 (applicationDidFinishLaunching) is the one Application::run calls.
static unsigned long appDelegateVtable[7] = {
    0x2debd0,  // ~AppDelegate (D2)
    0x2decdc,  // ~AppDelegate (D0)
    0x2ded60,  // applicationDidFinishLaunching
    0x2df038,  // applicationDidEnterBackground
    0x2df084,  // applicationWillEnterForeground
    0x5f1ebc,  // Application::setAnimationInterval
    0x2ded00,  // initGLContextAttrs
};

namespace cocos2d {
class Application {
 public:
  // Application::sm_pSharedApplication lives in the data image at 0xac19a0; the lifted getInstance reads it there.
  Application() : vtable_(&appDelegateVtable[0]) {
    *reinterpret_cast<Application**>(lift_load(&LIFT_DATA_AT(0xac19a0), 0, 8)) = this;
  }

 private:
  // Object offset 0 holds the vptr, which is what the lifted code dereferences.
  const void* vtable_;
};
}  // namespace cocos2d

class AppDelegate : public cocos2d::Application {
 private:
  void* field8_ = nullptr;
};
static_assert(sizeof(AppDelegate) == 0x10, "AppDelegate layout must match the binary");

// The log tag is the string at 0x9c7120 in the binary.
void cocos_android_app_init(JNIEnv*) {
  __android_log_print(3, "main", "cocos_android_app_init");
  // The instance is kept alive only through the data-image Application::sm_pSharedApplication slot.
  new AppDelegate();
}

extern "C" jint JNI_OnLoad(JavaVM* vm, void*) {
  cocos2d_JniHelper_setJavaVM(vm);
  cocos_android_app_init(static_cast<JNIEnv*>(cocos2d_JniHelper_getEnv()));
  return JNI_VERSION_1_4;
}
