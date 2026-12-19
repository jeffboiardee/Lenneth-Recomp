// Hand port of cocos2d::JniHelper::setJavaVM and cacheEnv from libMyGame.so (CRI's Cocos2d-x
// 3.13.1 fork). The lifted cacheEnv returned void and dropped the JNIEnv* it computed, so the
// port is written by hand. The state both functions use is defined here, with the types that
// ghidra_shim.h declares for the lifted callers.

#include <android/log.h>
#include <jni.h>
#include <pthread.h>

// Stores the pthread key that holds each thread's JNIEnv*. Declared as pthread_key_t in ghidra_shim.h.
unsigned int DAT_00d53d60;

static JavaVM* g_javaVM;
// The lifted code reads and writes the JavaVM* through this pointer.
void* PTR__psJavaVM_00bc0d70 = &g_javaVM;

static void detachCurrentThread(void*) {
  __android_log_print(3, "JniHelper", "JniHelper::getJavaVM(), pthread_self() = %ld",
                      (long)pthread_self());
  g_javaVM->DetachCurrentThread();
}

void cocos2d_JniHelper_setJavaVM(JavaVM* vm) {
  __android_log_print(3, "JniHelper", "JniHelper::setJavaVM(%p), pthread_self() = %ld",
                      static_cast<void*>(vm), (long)pthread_self());
  g_javaVM = vm;
  pthread_key_t key;
  int rc = pthread_key_create(&key, detachCurrentThread);
  if (rc == 0) {
    DAT_00d53d60 = key;
  } else {
    __android_log_print(6, "JniHelper", "pthread_key_create failed: %d", rc);
  }
}

void* cocos2d_JniHelper_cacheEnv(_JavaVM* vm) {
  JNIEnv* env = nullptr;
  jint rc = vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_4);
  if (rc == JNI_EVERSION) {
    __android_log_print(6, "JniHelper", "JNI interface version 1.4 not supported");
    __android_log_print(6, "JniHelper", "Failed to get the environment using GetEnv()");
    return nullptr;
  }
  if (rc == JNI_EDETACHED) {
    if (vm->AttachCurrentThread(&env, nullptr) < 0) {
      __android_log_print(6, "JniHelper", "Failed to get the environment using AttachCurrentThread()");
      return nullptr;
    }
  } else if (rc != JNI_OK) {
    __android_log_print(6, "JniHelper", "Failed to get the environment using GetEnv()");
    return nullptr;
  }
  pthread_setspecific(DAT_00d53d60, env);
  return env;
}

// The lifted getEnv dropped the value it read, so the hand port returns it.
void* cocos2d_JniHelper_getEnv() {
  void* env = pthread_getspecific(DAT_00d53d60);
  if (env == nullptr) env = cocos2d_JniHelper_cacheEnv(g_javaVM);
  return env;
}
