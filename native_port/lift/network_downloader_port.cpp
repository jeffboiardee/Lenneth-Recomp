#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::network::_preloadJavaDownloaderClass (Ghidra 0x7ebd28, vaddr 0x6ebd28). The generated body
// caches the Android Java downloader class through JNI. This desktop build has no JVM, so the cache is skipped.
void cocos2d_network__preloadJavaDownloaderClass(void) LIFT_C_LABEL("cocos2d_network__preloadJavaDownloaderClass");

void cocos2d_network__preloadJavaDownloaderClass(void) {}

static lift_fn_register lift_reg_preload_java_downloader(0x6ebd28UL,
    reinterpret_cast<void *>(&cocos2d_network__preloadJavaDownloaderClass));
