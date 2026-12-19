#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0083ebe0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0083ebe0");
// showStats @ 0x83cff8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* cocos2d_Director_showStats() */

void __thiscall cocos2d_Director_showStats(Director *self)

{
  long lVar1;
  long lVar2;
  long lVar3;
  undefined *puVar4;
  long *plVar5;
  float fVar6;
  float fVar7;
    alignas(8) unsigned char frame_80[0x18];
  char acStack_68 [32];
  long local_48;
  
  lVar3 = tpidr_el0;
  local_48 = *(long *)(lVar3 + 0x28);
  if (((unsigned char *)self)[0x1a8] != (unsigned char)0x0) {
    cocos2d_Director_createStatsLabel(self);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1a8) = 0x0;
  }
  fVar7 = *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0x10c);
  *(float *)(((unsigned char *)self) + 0x10c) = fVar7;
  if ((((((unsigned char *)self)[0x109] != (unsigned char)0x0) && (*(long *)(((unsigned char *)self) + 0x118) != 0)) &&
      (*(long *)(((unsigned char *)self) + 0x120) != 0)) && (*(long *)(((unsigned char *)self) + 0x128) != 0)) {
    *(uint32_t *)&_DAT_00c14c80 = (uint32_t)(*(float *)(((unsigned char *)self) + 0xe8) * 0.1 + _DAT_00c14c80 * 0.9);
    fVar6 = 1.0 / _DAT_00c14c80;
    *(float *)(((unsigned char *)self) + 0x110) = fVar6;
    if (0.1 < fVar7) {
      FUN_0083ebe0((double)fVar6,(double)*(float *)(((unsigned char *)self) + 0x138),acStack_68);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x118));
      lift_string_lift_string(((lift_string *)frame_80),acStack_68);
                    /* try { // try from 0083d0dc to 0083d0e7 has its CatchHandler @ 0083d258 */
      lift_icall((void *)(*plVar5 + 0x540), plVar5,((lift_string *)frame_80));
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_80 + 0x10))));
      }
      *(undefined4 *)(((unsigned char *)self) + 0x10c) = 0;
    }
    lVar1 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_name + *(long *)(((unsigned char *)self) + 0x198));
    lVar2 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + *(long *)(((unsigned char *)self) + 0x198));
    if (lVar1 != (decltype(lVar1))lift_load(&DAT_00d875e0, 0, 8)) {
      FUN_0083ebe0(acStack_68);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x120));
      lift_string_lift_string(((lift_string *)frame_80),acStack_68);
                    /* try { // try from 0083d14c to 0083d157 has its CatchHandler @ 0083d254 */
      lift_icall((void *)(*plVar5 + 0x540), plVar5,((lift_string *)frame_80));
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_80 + 0x10))));
      }
      *(uint64_t *)&DAT_00d875e0 = (uint64_t)(lVar1);
    }
    if (lVar2 != (decltype(lVar2))lift_load(&DAT_00d875e8, 0, 8)) {
      FUN_0083ebe0(acStack_68);
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x128));
      lift_string_lift_string(((lift_string *)frame_80),acStack_68);
                    /* try { // try from 0083d1a8 to 0083d1b3 has its CatchHandler @ 0083d250 */
      lift_icall((void *)(*plVar5 + 0x540), plVar5,((lift_string *)frame_80));
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_80 + 0x10))));
      }
      *(uint64_t *)&DAT_00d875e8 = (uint64_t)(lVar2);
    }
    puVar4 = (decltype(puVar4))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x128) + 0x348), *(long **)(((unsigned char *)self) + 0x128),*(undefined8 *)(((unsigned char *)self) + 0x198),lift_load(&PTR_IDENTITY_00bc2df0, 0, 8),0);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x120) + 0x348), *(long **)(((unsigned char *)self) + 0x120),*(undefined8 *)(((unsigned char *)self) + 0x198),puVar4,0);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x118) + 0x348), *(long **)(((unsigned char *)self) + 0x118),*(undefined8 *)(((unsigned char *)self) + 0x198),puVar4,0);
  }
  if (*(long *)(lVar3 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_showStats(0x73cff8UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_showStats));
