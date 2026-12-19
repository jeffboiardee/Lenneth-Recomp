// Host stand-in for the NDK <jni.h>. Only the members the hand-ported JNI code calls are declared.
// There is no JVM on the host. GetEnv hands out an opaque JNIEnv token: the boot path only passes it along,
// and JNIEnv has no function table here, so any code that calls through it fails to compile instead of
// silently running.
#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>

typedef int32_t jint;

#define JNI_OK 0
#define JNI_EDETACHED (-2)
#define JNI_EVERSION (-3)
#define JNI_VERSION_1_4 0x00010004

struct _JNIEnv {};
struct _JavaVM;
typedef _JNIEnv JNIEnv;
typedef _JavaVM JavaVM;

struct _JavaVM {
  jint GetEnv(void** penv, jint version) {
    (void)version;
    static _JNIEnv token;
    *penv = &token;
    return JNI_OK;
  }
  jint AttachCurrentThread(JNIEnv** penv, void* args) {
    (void)args;
    return GetEnv(reinterpret_cast<void**>(penv), JNI_VERSION_1_4);
  }
  jint DetachCurrentThread() {
    return JNI_OK;
  }
};
