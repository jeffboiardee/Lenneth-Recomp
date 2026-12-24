// The host functions that lifted code imports by name (lift/host_symbols.cpp), with their real types, so that calls
// through the function table get a calling-convention adapter. Stands in for dlsym(RTLD_DEFAULT, ...).
#include <csetjmp>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>

#include <pthread.h>

#define GL_GLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

#include "native_port/win/lift_abi.h"
#include <dlfcn.h>

extern "C" {
void lift_ndk_ios_base_clear(void *self, unsigned state);
void lift_ndk_random_device_ctor(void *self, const void *);
unsigned lift_ndk_random_device_call(void *);
long long __android_log_print(...);
int __cxa_guard_acquire(void *);
void __cxa_guard_release(void *);
}

namespace {

// Widths as on Android arm64 (long is 64 bits there).
#ifdef _WIN32
long long host_ftell(FILE *f) { return _ftelli64(f); }
#else
long long host_ftell(FILE *f) { return ftello(f); }
#endif
void *host_memcpy_chk(void *d, const void *s, std::size_t n, std::size_t) { return std::memcpy(d, s, n); }
const char *host_strchr_chk(const char *s, int c, std::size_t) { return std::strchr(s, c); }
std::size_t host_strlen_chk(const char *s, std::size_t) { return std::strlen(s); }
void host_stack_chk_fail() { std::abort(); }
// Game exceptions cannot be unwound through the host frames.
void host_cxa_throw(void *, void *, void *) {
    std::fprintf(stderr, "lift: the game threw a C++ exception\n");
    std::abort();
}
std::uint64_t host_pthread_self() { return static_cast<std::uint64_t>(pthread_self()); }
void *host_glMapBufferOES(GLenum target, GLenum access) {
    static const auto fn = reinterpret_cast<PFNGLMAPBUFFEROESPROC>(eglGetProcAddress("glMapBufferOES"));
    return fn != nullptr ? fn(target, access) : nullptr;
}
GLboolean host_glUnmapBufferOES(GLenum target) {
    static const auto fn = reinterpret_cast<PFNGLUNMAPBUFFEROESPROC>(eglGetProcAddress("glUnmapBufferOES"));
    return fn != nullptr ? fn(target) : GL_FALSE;
}
// The original passes AArch64 variadic lists, which asm2c formats itself (lift_vsnprintf_va).
void host_unsupported() {
    std::fprintf(stderr, "lift: setjmp / longjmp called through the function table\n");
    std::abort();
}

const std::unordered_map<std::string, void *> &host_functions() {
#define HOST(name) {#name, lift_fnptr(&::name)}
#define HOST_AS(name, fn) {#name, lift_fnptr(&fn)}
#define HOST_T(name, type) {#name, lift_fnptr(static_cast<type>(&::name))}
    static const std::unordered_map<std::string, void *> table = {
        HOST(__android_log_print), HOST(__cxa_guard_acquire), HOST(__cxa_guard_release),
        HOST_AS(__cxa_throw, host_cxa_throw), HOST_AS(__memcpy_chk, host_memcpy_chk),
        HOST_AS(__stack_chk_fail, host_stack_chk_fail), HOST_AS(__strchr_chk, host_strchr_chk),
        HOST_AS(__strlen_chk, host_strlen_chk),
        HOST(abort), HOST(atof), HOST(calloc), HOST(exit), HOST(fputc), HOST(fread), HOST(free),
        HOST_AS(ftell, host_ftell), HOST(getenv), HOST(malloc), HOST(memcmp), HOST(memcpy), HOST(memmove), HOST(memset),
        HOST(realloc), HOST(strcmp), HOST(strlen), HOST(strncmp), HOST(strncpy), HOST(strtod),
        HOST_T(memchr, const void *(*)(const void *, int, std::size_t)),
        HOST_T(strchr, const char *(*)(const char *, int)), HOST_T(strrchr, const char *(*)(const char *, int)),
        HOST_T(strstr, const char *(*)(const char *, const char *)),
        HOST_T(fmodf, float (*)(float, float)), HOST_T(logf, float (*)(float)), HOST_T(tanf, float (*)(float)),
        HOST_T(log, double (*)(double)), HOST_T(pow, double (*)(double, double)),
        HOST_T(fprintf, int (*)(FILE *, const char *, ...)), HOST_T(sprintf, int (*)(char *, const char *, ...)),
        HOST_T(sscanf, int (*)(const char *, const char *, ...)),
        HOST_T(vsnprintf, int (*)(char *, std::size_t, const char *, va_list)),
        HOST(pthread_getspecific), HOST(pthread_setspecific), HOST_AS(pthread_self, host_pthread_self),
        HOST_AS(setjmp, host_unsupported), HOST_AS(longjmp, host_unsupported),
        HOST(lift_ndk_ios_base_clear), HOST(lift_ndk_random_device_ctor), HOST(lift_ndk_random_device_call),
        HOST(eglGetProcAddress), HOST_AS(glMapBufferOES, host_glMapBufferOES), HOST_AS(glUnmapBufferOES, host_glUnmapBufferOES),
        HOST(glActiveTexture),
        HOST(glAttachShader),
        HOST(glBindAttribLocation),
        HOST(glBindBuffer),
        HOST(glBindFramebuffer),
        HOST(glBindTexture),
        HOST(glBlendEquation),
        HOST(glBlendFunc),
        HOST(glBufferData),
        HOST(glBufferSubData),
        HOST(glCheckFramebufferStatus),
        HOST(glClear),
        HOST(glClearColor),
        HOST(glClearDepthf),
        HOST(glClearStencil),
        HOST(glColorMask),
        HOST(glCompileShader),
        HOST(glCompressedTexImage2D),
        HOST(glCreateProgram),
        HOST(glCreateShader),
        HOST(glCullFace),
        HOST(glDeleteBuffers),
        HOST(glDeleteFramebuffers),
        HOST(glDeleteProgram),
        HOST(glDeleteRenderbuffers),
        HOST(glDeleteShader),
        HOST(glDeleteTextures),
        HOST(glDepthFunc),
        HOST(glDepthMask),
        HOST(glDisable),
        HOST(glDisableVertexAttribArray),
        HOST(glDrawArrays),
        HOST(glDrawElements),
        HOST(glEnable),
        HOST(glEnableVertexAttribArray),
        HOST(glFramebufferRenderbuffer),
        HOST(glFramebufferTexture2D),
        HOST(glFrontFace),
        HOST(glGenBuffers),
        HOST(glGenTextures),
        HOST(glGenerateMipmap),
        HOST(glGetActiveAttrib),
        HOST(glGetActiveUniform),
        HOST(glGetAttribLocation),
        HOST(glGetBooleanv),
        HOST(glGetError),
        HOST(glGetIntegerv),
        HOST(glGetProgramInfoLog),
        HOST(glGetProgramiv),
        HOST(glGetShaderInfoLog),
        HOST(glGetShaderSource),
        HOST(glGetShaderiv),
        HOST(glGetString),
        HOST(glGetUniformLocation),
        HOST(glIsEnabled),
        HOST(glLineWidth),
        HOST(glLinkProgram),
        HOST(glPixelStorei),
        HOST(glReadPixels),
        HOST(glScissor),
        HOST(glShaderSource),
        HOST(glTexImage2D),
        HOST(glTexParameteri),
        HOST(glTexSubImage2D),
        HOST(glUniform1f),
        HOST(glUniform1fv),
        HOST(glUniform1i),
        HOST(glUniform2f),
        HOST(glUniform2fv),
        HOST(glUniform3f),
        HOST(glUniform3fv),
        HOST(glUniform4f),
        HOST(glUniform4fv),
        HOST(glUniformMatrix3fv),
        HOST(glUniformMatrix4fv),
        HOST(glUseProgram),
        HOST(glVertexAttribPointer),
        HOST(glViewport),
    };
#undef HOST
#undef HOST_AS
#undef HOST_T
    return table;
}

}  // namespace

// lift/host_symbols.cpp binds the imports through this (win/translate_sources.py renames its dlsym calls): the host's
// own dlsym stays for SDL and the GL drivers on Linux.
extern "C" void *lift_host_dlsym(void *, const char *name) {
    const auto &table = host_functions();
    const auto it = table.find(name);
    return it != table.end() ? it->second : nullptr;
}
#ifdef _WIN32
extern "C" void *dlsym(void *handle, const char *name) { return lift_host_dlsym(handle, name); }
extern "C" void *dlopen(const char *, int) { return nullptr; }
extern "C" const char *dlerror(void) { return "not available on Windows"; }
#endif
