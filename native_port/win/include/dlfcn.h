#pragma once
// dlsym over the fixed list of host functions the lifted code imports (win/host_functions.cpp).
#define RTLD_DEFAULT ((void *)0)
#define RTLD_NOW 2
#define RTLD_LOCAL 0
struct Dl_info {
    const char *dli_fname;
    void *dli_fbase;
    const char *dli_sname;
    void *dli_saddr;
};
extern "C" void *dlsym(void *handle, const char *name);
extern "C" void *dlopen(const char *path, int flags);
extern "C" const char *dlerror(void);
extern "C" int dladdr(const void *address, Dl_info *info);
