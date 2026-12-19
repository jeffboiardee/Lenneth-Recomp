#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CommonDialog @ 0x4bbfd8

/* CommonDialog_CommonDialog(cocos2d::Node*, float, float, float, float, unsigned int, bool,
   CommonDialogTextDispBase*, int) */

void __thiscall
CommonDialog_CommonDialog(CommonDialog *self,Node *param_1,float param_2,float param_3,float param_4,float param_5,
          uint param_6,bool param_7,CommonDialogTextDispBase *param_8,int param_9)

{
  undefined *puVar1;
  
  CommonDialogWindowBase_CommonDialogWindowBase((CommonDialogWindowBase *)self,param_1,param_2,param_3,param_4,param_5,param_6,param_9)
  ;
                    /* try { // try from 004bc00c to 004bc017 has its CatchHandler @ 004bc0a4 */
  CommonDialogButtons_CommonDialogButtons((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),(CommonDialogWindowBase *)self);
  *(CommonDialog **)(((unsigned char *)self) + 600) = self;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x269) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x2d8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2d0) = 0x0;
  *(uint *)(((unsigned char *)self) + 0x2e4) = param_6;
  ((unsigned char *)self)[0x268] = (unsigned char)param_7;
  *(undefined8 *)(((unsigned char *)self) + 0x278) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x270) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x288) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x280) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x298) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x290) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c0) = 0;
  *(Node **)(((unsigned char *)self) + 0x2e8) = param_1;
  if (param_8 == (CommonDialogTextDispBase *)0x0) {
                    /* try { // try from 004bc050 to 004bc057 has its CatchHandler @ 004bc094 */
    param_8 = (decltype(param_8))lift_new(0x50);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc20c0, 0, 8);
    *(long *)(((unsigned char *)param_8) + 0x18) = 0;
    *(long *)(((unsigned char *)param_8) + 0x10) = 0;
    *(long *)(((unsigned char *)param_8) + 0x28) = 0;
    *(long *)(((unsigned char *)param_8) + 0x20) = 0;
    *(long *)(((unsigned char *)param_8) + 0x38) = 0;
    *(long *)(((unsigned char *)param_8) + 0x30) = 0;
    *(undefined **)param_8 = puVar1 + 0x10;
    *(CommonDialog **)(((unsigned char *)param_8) + 8) = self;
    *(undefined8 *)(((unsigned char *)param_8) + 0x45) = 0;
    *(undefined8 *)(((unsigned char *)param_8) + 0x3d) = 0;
  }
  *(CommonDialogTextDispBase **)(((unsigned char *)self) + 0x260) = param_8;
  return;
}


static lift_fn_register lift_reg_CommonDialog_CommonDialog(0x3bbfd8UL, (void *)static_cast<void (*)(CommonDialog *, Node *, float, float, float, float, uint, bool, CommonDialogTextDispBase *, int)>(&CommonDialog_CommonDialog));
