#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_003f6fa4 @ 0x3f6fa4

void FUN_003f6fa4(long *param_1,long *param_2) LIFT_C_LABEL("FUN_003f6fa4");
void FUN_003f6fa4(long *param_1,long *param_2)

{
  long lVar1;
  long *plVar2;
  long *plVar3;
  long local_60 [5];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (param_2 != param_1) {
    plVar2 = (long *)param_1[4];
    if (plVar2 == param_1) {
      if ((long *)param_2[4] == param_2) {
                    /* try { // try from 003f706c to 003f7073 has its CatchHandler @ 003f7104 */
        lift_icall((void *)(*plVar2 + 0x18), plVar2,local_60);
        lift_icall((void *)(*(long *)param_1[4] + 0x20), param_1[4]);
        param_1[4] = 0;
                    /* try { // try from 003f7094 to 003f709b has its CatchHandler @ 003f7104 */
        lift_icall((void *)(*(long *)param_2[4] + 0x18), (long *)param_2[4],param_1);
        lift_icall((void *)(*(long *)param_2[4] + 0x20), param_2[4]);
        param_2[4] = 0;
        param_1[4] = (long)param_1;
                    /* try { // try from 003f70bc to 003f70c7 has its CatchHandler @ 003f7104 */
        lift_icall((void *)(local_60[0] + 0x18), local_60,param_2);
        lift_icall((void *)(local_60[0] + 0x20), local_60);
      }
      else {
                    /* try { // try from 003f700c to 003f7013 has its CatchHandler @ 003f7108 */
        lift_icall((void *)(*plVar2 + 0x18), plVar2,param_2);
        lift_icall((void *)(*(long *)param_1[4] + 0x20), param_1[4]);
        param_1[4] = param_2[4];
      }
      param_2[4] = (long)param_2;
    }
    else {
      plVar3 = (long *)param_2[4];
      if (param_2 == plVar3) {
                    /* try { // try from 003f7038 to 003f7043 has its CatchHandler @ 003f7108 */
        lift_icall((void *)(*plVar3 + 0x18), plVar3,param_1);
        lift_icall((void *)(*(long *)param_2[4] + 0x20), param_2[4]);
        param_2[4] = param_1[4];
        param_1[4] = (long)param_1;
      }
      else {
        param_1[4] = (long)plVar3;
        param_2[4] = (long)plVar2;
      }
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_003f6fa4(0x2f6fa4UL, (void *)static_cast<void (*)(long *, long *)>(&FUN_003f6fa4));
