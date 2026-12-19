#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllData @ 0x40391c

/* ss_ResourceManager_removeAllData() */

void __thiscall ss_ResourceManager_removeAllData(ResourceManager *self)

{
  long lVar1;
  long lVar2;
    alignas(8) unsigned char frame_40[0x18];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  lVar2 = *(long *)(((unsigned char *)self) + 0x20);
  while (lVar2 != 0) {
    lift_string_basic_string(((lift_string *)frame_40),(void *)(*(long *)(((unsigned char *)self) + 0x10) + 0x20));
                    /* try { // try from 00403960 to 0040396b has its CatchHandler @ 004039b8 */
    ss_ResourceManager_removeData(self,(void *)((lift_string *)frame_40));
    if (((byte)((unsigned char *)frame_40)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_40 + 0x10))));
    }
    lVar2 = *(long *)(((unsigned char *)self) + 0x20);
  }
  lift_tree_destroy((void
             *)(((unsigned char *)self) + 0x10),*(__tree_node **)(((unsigned char *)self) + 0x18));
  *(ResourceManager **)(((unsigned char *)self) + 0x10) = (ResourceManager *)(((unsigned char *)self) + 0x18);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_removeAllData(0x30391cUL, (void *)static_cast<void (*)(ResourceManager *)>(&ss_ResourceManager_removeAllData));
