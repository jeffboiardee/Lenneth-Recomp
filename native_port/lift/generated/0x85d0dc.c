#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ZipFile @ 0x85d0dc

/* cocos2d_ZipFile_ZipFile(lift_string const&, lift_string const&) */

void __thiscall cocos2d_ZipFile_ZipFile__0x85d0dc(ZipFile *self,void *param_1,void *param_2)

{
  char *pcVar1;
  long lVar2;
  void *pvVar3;
  long *plVar4;
  undefined8 uVar5;
  byte local_60 [16];
  char *local_50;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3db8) + 0x10;
  pvVar3 = (decltype(pvVar3))lift_new(0x30);
  *(undefined8 *)((long)pvVar3 + 0x10) = 0;
  *(undefined8 *)((long)pvVar3 + 8) = 0;
  *(undefined8 *)((long)pvVar3 + 0x20) = 0;
  *(undefined8 *)((long)pvVar3 + 0x18) = 0;
  *(undefined4 *)((long)pvVar3 + 0x28) = 0x3f800000;
  *(void **)(((unsigned char *)self) + 8) = pvVar3;
  plVar4 = (long *)cocos2d_FileUtils_getInstance();
  lift_icall((void *)(*plVar4 + 0xe0), local_60,plVar4,param_1);
  pcVar1 = (char *)((ulong)local_60 | 1);
  if ((local_60[0] & 1) != 0) {
    pcVar1 = (char *)(local_50);
  }
                    /* try { // try from 0085d16c to 0085d16f has its CatchHandler @ 0085d1c0 */
  uVar5 = (decltype(uVar5))cocos2d_unzOpen(pcVar1);
  **(undefined8 **)(((unsigned char *)self) + 8) = uVar5;
  if ((local_60[0] & 1) != 0) {
    lift_delete(local_50);
  }
  cocos2d_ZipFile_setFilter(self,param_2);
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_ZipFile_ZipFile(0x75d0dcUL, (void *)static_cast<void (*)(ZipFile *, void *, void *)>(&cocos2d_ZipFile_ZipFile__0x85d0dc));
