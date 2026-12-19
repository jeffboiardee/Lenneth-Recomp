#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0042b434 @ 0x42b434

void FUN_0042b434(lift_string
                  *param_1,byte *param_2,char *param_3) LIFT_C_LABEL("FUN_0042b434");
void FUN_0042b434(lift_string
                  *param_1,byte *param_2,char *param_3)

{
  size_t sVar1;
  size_t __n;
  lift_string *__dest;
  ulong uVar2;
  
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  if ((*param_2 & 1) == 0) {
    __n = (size_t)(*param_2 >> 1);
    sVar1 = strlen(param_3);
    param_2 = param_2 + 1;
  }
  else {
    __n = *(size_t *)(param_2 + 8);
    sVar1 = strlen(param_3);
    param_2 = *(byte **)(param_2 + 0x10);
  }
  uVar2 = __n + sVar1;
  if (0xffffffffffffffef < uVar2) {
                    /* WARNING: Subroutine does not return */
    lift_unreachable();
  }
  if (uVar2 < 0x17) {
    __dest = (lift_string *)(param_1 + 1);
    *param_1 = SUB41((int)__n << 1,0);
  }
  else {
    uVar2 = uVar2 + 0x10 & 0xfffffffffffffff0;
    __dest = (lift_string *)(lift_new(uVar2));
    *(size_t *)(param_1 + 8) = __n;
    *(lift_string **)
     (param_1 + 0x10) = __dest;
    *(ulong *)param_1 = uVar2 | 1;
  }
  if (__n != 0) {
    memcpy(__dest,param_2,__n);
  }
  ((unsigned char *)__dest)[__n] = (unsigned char)0x0;
                    /* try { // try from 0042b4cc to 0042b523 has its CatchHandler @ 0042b524 */
  lift_string_append(param_1,param_3,sVar1);
  return;
}


static lift_fn_register lift_reg_FUN_0042b434(0x32b434UL, (void *)static_cast<void (*)(lift_string
                  *, byte *, char *)>(&FUN_0042b434));
