#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// ~CommonDialog @ 0x4bc104

/* CommonDialog_dtor() */

void __thiscall CommonDialog_dtor(CommonDialog *self)

{
  undefined *puVar1;
  ulong uVar2;
  CSprSSBP *this_00;
  void *pvVar3;
  ScrollModule *this_01;
  CSSBPManager *this_02;
  ulong uVar4;
  ulong uVar5;
  
  *(undefined8 *)(((unsigned char *)self) + 0x290) = *(undefined8 *)(((unsigned char *)self) + 0x288);
  *(undefined8 *)(((unsigned char *)self) + 0x278) = *(undefined8 *)(((unsigned char *)self) + 0x270);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  if (((unsigned char *)self)[0x2d0] != (unsigned char)0x0) {
    if (*(long *)(((unsigned char *)self) + 0x2c0) != *(long *)(((unsigned char *)self) + 0x2b8)) {
      uVar2 = 1;
      uVar5 = 0;
      do {
        uVar4 = uVar2;
        this_02 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
        if (this_02 == (CSSBPManager *)0x0) {
                    /* try { // try from 004bc16c to 004bc173 has its CatchHandler @ 004bc2c0 */
          this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bc178 to 004bc17b has its CatchHandler @ 004bc2ac */
          CSSBPManager_CSSBPManager(this_02);
          *(CSSBPManager **)puVar1 = this_02;
        }
                    /* try { // try from 004bc180 to 004bc1ab has its CatchHandler @ 004bc2c0 */
        this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5, 5);
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x2c0) - *(long *)(((unsigned char *)self) + 0x2b8) >> 4) <= uVar5) {
                    /* try { // try from 004bc298 to 004bc29f has its CatchHandler @ 004bc2a0 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_DestroySSAE(this_00,*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0x2b8) + uVar5 * 0x10));
        uVar2 = (ulong)((int)uVar4 + 1);
        uVar5 = uVar4;
      } while (uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x2c0) - *(long *)(((unsigned char *)self) + 0x2b8) >> 4));
    }
    if (((unsigned char *)self)[0x2e0] == (unsigned char)0x0) {
                    /* try { // try from 004bc1e0 to 004bc1e7 has its CatchHandler @ 004bc2a4 */
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e8) + 0x270), *(long **)(((unsigned char *)self) + 0x2e8),*(undefined8 *)(((unsigned char *)self) + 0x2d8),1);
    }
  }
  if (*(long **)(((unsigned char *)self) + 0x260) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 8), *(long **)(((unsigned char *)self) + 0x260));
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x2b8);
  *(undefined8 *)(((unsigned char *)self) + 0x260) = 0;
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x2c0) = pvVar3;
    lift_delete(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x2a0);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x2a8) = pvVar3;
    lift_delete(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x288);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x290) = pvVar3;
    lift_delete(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x270);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x278) = pvVar3;
    lift_delete(pvVar3);
  }
  CommonDialogButtons_dtor((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0));
                    /* try { // try from 004bc254 to 004bc25b has its CatchHandler @ 004bc2a8 */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x270), *(long **)(((unsigned char *)self) + 0x10),*(undefined8 *)(((unsigned char *)self) + 0x18),1);
  this_01 = (ScrollModule *)(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
  if (this_01 != (ScrollModule *)0x0) {
    ScrollModule_dtor(this_01);
    lift_delete(this_01);
    *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x18) = 0;
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_dtor(0x3bc104UL, (void *)static_cast<void (*)(CommonDialog *)>(&CommonDialog_dtor));
