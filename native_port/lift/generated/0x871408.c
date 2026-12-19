#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long * FUN_00871560(void
                    *param_1,ulong param_2,byte *param_3) LIFT_C_LABEL("FUN_00871560");
// FUN_00871408 @ 0x871408

long * FUN_00871408(long *param_1,long *param_2) LIFT_C_LABEL("FUN_00871408");
long * FUN_00871408(long *param_1,long *param_2)

{
  void *pvVar1;
  byte bVar2;
  ulong uVar3;
  long lVar4;
  long lVar5;
  long *plVar6;
  undefined8 uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  long *plVar11;
  undefined2 uVar12;
  __murmur2_or_cityhash<unsigned long,64ul> a_Stack_40 [8];
  long local_38;
  
  lVar4 = tpidr_el0;
  local_38 = *(long *)(lVar4 + 0x28);
  bVar2 = *(byte *)(param_2 + 2);
  uVar8 = param_2[3];
  pvVar1 = (void *)param_2[4];
  if ((bVar2 & 1) == 0) {
    pvVar1 = (void *)((long)param_2 + 0x11);
    uVar8 = (ulong)(bVar2 >> 1);
  }
                    /* try { // try from 0087144c to 00871457 has its CatchHandler @ 0087155c */
  lVar5 = std::__murmur2_or_cityhash<unsigned long,64ul>::operator()
                    (a_Stack_40,pvVar1,uVar8);
  param_2[1] = lVar5;
  plVar6 = (long *)FUN_00871560((void
                    *)(param_1), (ulong)(lVar5), (byte *)(param_2 + 2));
  if (plVar6 != (long *)0x0) {
    uVar7 = 0;
    param_2 = plVar6;
    goto LAB_00871530;
  }
  uVar8 = param_1[1];
  uVar10 = param_2[1];
  uVar7 = (decltype(uVar7))CONCAT17(POPCOUNT((char)(uVar8 >> 0x38)),
                   CONCAT16(POPCOUNT((char)(uVar8 >> 0x30)),
                            CONCAT15(POPCOUNT((char)(uVar8 >> 0x28)),
                                     CONCAT14(POPCOUNT((char)(uVar8 >> 0x20)),
                                              CONCAT13(POPCOUNT((char)(uVar8 >> 0x18)),
                                                       CONCAT12(POPCOUNT((char)(uVar8 >> 0x10)),
                                                                CONCAT11(POPCOUNT((char)(uVar8 >> 8)
                                                                                 ),
                                                                         POPCOUNT((char)uVar8)))))))
                  );
  uVar12 = (decltype(uVar12))NEON_uaddlv(uVar7,1);
  uVar9 = (decltype(uVar9))CONCAT62((int6)((ulong)uVar7 >> 0x10),uVar12) & 0xffffffff;
  if (uVar9 < 2) {
    uVar10 = uVar8 - 1 & uVar10;
  }
  else if (uVar8 <= uVar10) {
    uVar3 = 0;
    if (uVar8 != 0) {
      uVar3 = uVar10 / uVar8;
    }
    uVar10 = uVar10 - uVar3 * uVar8;
  }
  plVar11 = (long *)(*(long **)(*param_1 + uVar10 * 8));
  if (plVar11 == (long *)0x0) {
    plVar11 = (long *)(param_1 + 2);
    *param_2 = *plVar11;
    *plVar11 = (long)param_2;
    *(long **)(*param_1 + uVar10 * 8) = plVar11;
    if (*param_2 != 0) {
      uVar10 = *(ulong *)(*param_2 + 8);
      if (uVar9 < 2) {
        uVar10 = uVar10 & uVar8 - 1;
      }
      else if (uVar8 <= uVar10) {
        uVar9 = 0;
        if (uVar8 != 0) {
          uVar9 = uVar10 / uVar8;
        }
        uVar10 = uVar10 - uVar9 * uVar8;
      }
      plVar11 = (long *)(*param_1 + uVar10 * 8);
      goto LAB_0087151c;
    }
  }
  else {
    *param_2 = *plVar11;
LAB_0087151c:
    *plVar11 = (long)param_2;
  }
  uVar7 = 1;
  param_1[3] = param_1[3] + 1;
LAB_00871530:
  if (*(long *)(lVar4 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_2;
}


static lift_fn_register lift_reg_FUN_00871408(0x771408UL, (void *)static_cast<long * (*)(long *, long *)>(&FUN_00871408));
