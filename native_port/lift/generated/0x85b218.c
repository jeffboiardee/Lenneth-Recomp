#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0085b218 @ 0x85b218

long * FUN_0085b218(long *param_1,long param_2,long param_3,long param_4,long param_5,int param_6) LIFT_C_LABEL("FUN_0085b218");
long * FUN_0085b218(long *param_1,long param_2,long param_3,long param_4,long param_5,int param_6)

{
  ulong __n;
  long lVar1;
  long lVar2;
  ulong uVar3;
  long lVar4;
  void *pvVar5;
  ulong local_80;
  ulong local_78;
  void *local_70;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  if (param_1 == (long *)0x0) goto LAB_0085b374;
  lVar4 = param_3 - param_2;
  __n = *(long *)(param_5 + 0x18) - (param_4 - param_2);
  if (__n == 0 || *(long *)(param_5 + 0x18) < param_4 - param_2) {
    __n = 0;
  }
  if ((lVar4 < 1) || (lVar2 = lift_icall((void *)(*param_1 + 0x60), param_1,param_2,lVar4), lVar2 == lVar4)
     ) {
    if (0 < (long)__n) {
      local_78 = 0;
      local_70 = (void *)0x0;
      local_80 = 0;
      if (__n < 0x17) {
        pvVar5 = (void *)((ulong)&local_80 | 1);
        local_80 = (ulong)(byte)((int)__n << 1);
      }
      else {
        uVar3 = __n + 0x10 & 0xfffffffffffffff0;
        pvVar5 = (decltype(pvVar5))lift_new(uVar3);
        local_80 = uVar3 | 1;
        local_78 = __n;
        local_70 = pvVar5;
      }
      memset(pvVar5,param_6,__n);
      *(undefined1 *)((long)pvVar5 + __n) = 0;
      pvVar5 = (void *)((ulong)&local_80 | 1);
      if ((local_80 & 1) != 0) {
        pvVar5 = local_70;
      }
                    /* try { // try from 0085b314 to 0085b31f has its CatchHandler @ 0085b3ac */
      uVar3 = lift_icall((void *)(*param_1 + 0x60), param_1,pvVar5,__n);
      if ((local_80 & 1) != 0) {
        lift_delete(local_70);
      }
      if (uVar3 != __n) goto LAB_0085b370;
    }
    param_4 = param_4 - param_3;
    if ((param_4 < 1) ||
       (lVar4 = lift_icall((void *)(*param_1 + 0x60), param_1,param_3,param_4), lVar4 == param_4)) {
      *(undefined8 *)(param_5 + 0x18) = 0;
      goto LAB_0085b374;
    }
  }
LAB_0085b370:
  param_1 = (long *)0x0;
LAB_0085b374:
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_1;
}


static lift_fn_register lift_reg_FUN_0085b218(0x75b218UL, (void *)static_cast<long * (*)(long *, long, long, long, long, int)>(&FUN_0085b218));
