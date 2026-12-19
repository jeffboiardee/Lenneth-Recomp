#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkCreate @ 0x4caa54

/* FrameWallNode_checkCreate(cocos2d::Node*, int) */

void FrameWallNode_checkCreate(Node *param_1,int param_2)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc03d8, 0, 8);
  if (*(long *)lift_load(&PTR_s_instance_00bc03d8, 0, 8) == 0) {
    uVar2 = (decltype(uVar2))FrameWallNode_create();
    *(undefined8 *)puVar1 = uVar2;
                    /* WARNING: Could not recover jumptable at 0x004caab4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x200), param_1,uVar2,param_2);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FrameWallNode_checkCreate(0x3caa54UL, (void *)static_cast<void (*)(Node *, int)>(&FrameWallNode_checkCreate));
