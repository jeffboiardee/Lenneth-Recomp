#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// waitForQuit @ 0x889a50

/* cocos2d_TextureCache_waitForQuit() */

void __thiscall cocos2d_TextureCache_waitForQuit(TextureCache *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x128) = 0x1;
  std::condition_variable::notify_one();
  if (*(long *)(((unsigned char *)self) + 0x10) == 0) {
    return;
  }
  std::thread::join();
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureCache_waitForQuit(0x789a50UL, (void *)static_cast<void (*)(TextureCache *)>(&cocos2d_TextureCache_waitForQuit));
