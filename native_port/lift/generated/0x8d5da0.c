#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_008d5ecc(long *param_1,long *param_2) LIFT_C_LABEL("FUN_008d5ecc");
// init @ 0x8d5da0

/* cocos2d_EventListener_init(cocos2d::EventListener::Type, lift_string const&, std::function<void
   (cocos2d::Event*)> const&) */

undefined8 __thiscall
cocos2d_EventListener_init(EventListener *self,undefined4 param_2,
          lift_string *param_3,
          long *param_4)

{
  ulong uVar1;
  lift_string *pbVar2;
  long lVar3;
  long *plVar4;
  code *pcVar5;
  long alStack_80 [4];
  long *local_60;
  long local_48;
  
  local_60 = (long *)(alStack_80);
  lVar3 = tpidr_el0;
  local_48 = *(long *)(lVar3 + 0x28);
  plVar4 = (long *)param_4[4];
  if (plVar4 == (long *)0x0) {
    local_60 = (long *)0x0;
  }
  else if (param_4 == plVar4) {
    lift_icall((void *)(*plVar4 + 0x18), plVar4,alStack_80);
  }
  else {
    local_60 = (long *)lift_icall((void *)(*plVar4 + 0x10), plVar4);
  }
  FUN_008d5ecc((long *)(alStack_80), (long *)(((unsigned char *)self) + 0x10));
  if (alStack_80 == local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
  }
  else {
    if (local_60 == (long *)0x0) goto LAB_008d5e54;
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_008d5e54:
  *(undefined4 *)(((unsigned char *)self) + 0x40) = param_2;
  if ((lift_string *)
      (((unsigned char *)self) + 0x48) != param_3) {
    uVar1 = *(ulong *)(((unsigned char *)param_3) + 8);
    pbVar2 = *(lift_string **)
              (((unsigned char *)param_3) + 0x10);
    if (((byte)*(byte *)param_3 & 1) == 0) {
      pbVar2 = (lift_string *)(((unsigned char *)param_3) + 1);
      uVar1 = (ulong)((byte)*(byte *)param_3 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x48),(char *)pbVar2,uVar1);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x60) = 0x0;
  *(undefined2 *)(((unsigned char *)self) + 0x70) = 0x101;
  if (*(long *)(lVar3 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_EventListener_init(0x7d5da0UL, (void *)static_cast<undefined8 (*)(EventListener *, undefined4, lift_string *, long *)>(&cocos2d_EventListener_init));
