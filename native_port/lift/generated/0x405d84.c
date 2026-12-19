#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040e7c4(long *param_1,long *param_2);
// setUserDataCallback @ 0x405d84

/* ss_Player_setUserDataCallback(std::function<void (Player*, ss::UserData const*)>
   const&) */

void __thiscall ss_Player_setUserDataCallback(Player *self,function *param_1)

{
  long lVar1;
  function *pfVar2;
  code *pcVar3;
  long alStack_60 [4];
  long *local_40;
  long local_28;
  
  local_40 = (long *)(alStack_60);
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  pfVar2 = (function *)(*(function **)(((unsigned char *)param_1) + 0x20));
  if (pfVar2 == (function *)0x0) {
    local_40 = (long *)0x0;
  }
  else if (param_1 == pfVar2) {
    lift_icall((void *)(*(long *)((unsigned char *)pfVar2) + 0x18), pfVar2,alStack_60);
  }
  else {
    local_40 = (long *)lift_icall((void *)(*(long *)((unsigned char *)pfVar2) + 0x10), pfVar2);
  }
  FUN_0040e7c4((long *)(alStack_60), (long *)(((unsigned char *)self) + 0x17d0));
  if (alStack_60 == local_40) {
    pcVar3 = (code *)(*(void **)(*local_40 + 0x20));
  }
  else {
    if (local_40 == (long *)0x0) goto LAB_00405e2c;
    pcVar3 = (code *)(*(void **)(*local_40 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar3));
LAB_00405e2c:
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setUserDataCallback(0x305d84UL, (void *)static_cast<void (*)(Player *, function *)>(&ss_Player_setUserDataCallback));
