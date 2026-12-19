#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4af678

/* WindowManager_init() */

void __thiscall WindowManager_init(WindowManager *self)

{
  WINDOW_DATA *this_00;
  long lVar1;
  int local_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  std::vector<WindowManager::WINDOW_DATA,std::allocator<WindowManager::WINDOW_DATA>>
  ::reserve((void *
            )self,0xb);
  local_3c = 0;
  do {
    this_00 = (WINDOW_DATA *)(*(WINDOW_DATA **)(((unsigned char *)self) + 8));
    if (this_00 < *(WINDOW_DATA **)(((unsigned char *)self) + 0x10)) {
                    /* try { // try from 004af6e8 to 004af6ef has its CatchHandler @ 004af728 */
      WINDOW_DATA_WINDOW_DATA(this_00,local_3c,*(Node **)(((unsigned char *)self) + 0x18));
      *(WINDOW_DATA **)(((unsigned char *)self) + 8) = (WINDOW_DATA *)(((unsigned char *)this_00) + 0x140);
    }
    else {
      std::
      vector<WindowManager::WINDOW_DATA,std::allocator<WindowManager::WINDOW_DATA>>::
      __emplace_back_slow_path<int&,cocos2d::Node*&>
                ((void
                  *)self,&local_3c,(Node **)(((unsigned char *)self) + 0x18));
    }
    local_3c = local_3c + 1;
  } while (local_3c < 0xb);
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_init(0x3af678UL, (void *)static_cast<void (*)(WindowManager *)>(&WindowManager_init));
