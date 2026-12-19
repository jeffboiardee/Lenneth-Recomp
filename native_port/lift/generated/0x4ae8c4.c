#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4ae8c4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WindowManager_WINDOW_DATA_init() */

void __thiscall WindowManager_WINDOW_DATA_init(WINDOW_DATA *self)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined *puVar4;
  long *plVar5;
  
  if (((unsigned char *)self)[0x100] == (unsigned char)0x0) {
    iVar1 = *(int *)(((unsigned char *)self) + 0xf4);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x101) = 0x1;
    puVar4 = (decltype(puVar4))lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
    if (iVar1 < 3) {
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x10));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x18));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x20));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x28));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x30));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x38));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x40));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x48));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0xd0));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0xd8));
      lift_icall((void *)(*plVar5 + 0x138), plVar5,puVar4);
      lift_icall((void *)(*plVar5 + 0x160), plVar5,((unsigned char *)self)[0x101]);
    }
    uVar3 = (decltype(uVar3))lift_load(&_UNK_009e52d8, 0, 8);
    uVar2 = (decltype(uVar2))lift_load(&_DAT_009e52d0, 0, 8);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x0;
    *(undefined8 *)(((unsigned char *)self) + 0x108) = *(undefined8 *)(((unsigned char *)self) + 0xe8);
    *(undefined8 *)(((unsigned char *)self) + 0x130) = uVar3;
    *(undefined8 *)(((unsigned char *)self) + 0x128) = uVar2;
    *(undefined2 *)(((unsigned char *)self) + 0x102) = 0x101;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_init(0x3ae8c4UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_init));
