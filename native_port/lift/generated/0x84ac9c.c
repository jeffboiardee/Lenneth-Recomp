#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0084af9c(long *param_1,long *param_2) LIFT_C_LABEL("FUN_0084af9c");
// init @ 0x84ac9c

/* cocos2d_EventListenerCustom_init(lift_string const&, std::function<void
   (cocos2d::EventCustom*)> const&) */

uint __thiscall
cocos2d_EventListenerCustom_init__0x84ac9c(EventListenerCustom *self,void *param_1,function *param_2)

{
  long lVar1;
  uint uVar2;
  function *pfVar3;
  code *pcVar4;
  undefined **local_70;
  EventListenerCustom *pEStack_68;
  long *local_50;
  long local_38;
  
  local_50 = (long *)&local_70;
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  pfVar3 = (function *)(*(function **)(((unsigned char *)param_2) + 0x20));
  if (pfVar3 == (function *)0x0) {
    local_50 = (long *)0x0;
  }
  else if (param_2 == pfVar3) {
    lift_icall((void *)(*(long *)((unsigned char *)pfVar3) + 0x18), pfVar3,&local_70);
  }
  else {
    local_50 = (long *)lift_icall((void *)(*(long *)((unsigned char *)pfVar3) + 0x10), pfVar3);
  }
  FUN_0084af9c((long *)(&local_70), (long *)(((unsigned char *)self) + 0x80));
  if (&local_70 == (undefined ***)local_50) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x20));
LAB_0084ad44:
    lift_fcall((unsigned long)((unsigned long)pcVar4));
  }
  else if (local_50 != (long *)0x0) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x28));
    goto LAB_0084ad44;
  }
  local_70 = (undefined **)&PTR_LAB_00b9aa38;
  pEStack_68 = (EventListenerCustom *)(self);
  local_50 = (long *)&local_70;
                    /* try { // try from 0084ad5c to 0084ad6f has its CatchHandler @ 0084adc8 */
  uVar2 = (decltype(uVar2))cocos2d_EventListener_init((EventListener *)self,8,param_1,&local_70);
  if (&local_70 == (undefined ***)local_50) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x20));
  }
  else {
    if (local_50 == (long *)0x0) goto LAB_0084ad9c;
    pcVar4 = (code *)(*(void **)(*local_50 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar4));
LAB_0084ad9c:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2 & 1;
}


static lift_fn_register lift_reg_cocos2d_EventListenerCustom_init(0x74ac9cUL, (void *)static_cast<uint (*)(EventListenerCustom *, void *, function *)>(&cocos2d_EventListenerCustom_init__0x84ac9c));
