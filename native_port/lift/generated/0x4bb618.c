#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CommonDialogButtons @ 0x4bb618

/* CommonDialogButtons_CommonDialogButtons(CommonDialogWindowBase&) */

void __thiscall
CommonDialogButtons_CommonDialogButtons(CommonDialogButtons *self,CommonDialogWindowBase *param_1)

{
  CSprSSBP *this_00;
  
  *(CommonDialogWindowBase **)self = param_1;
  *(undefined2 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0xffffffffffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb2) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0xb4) = 0xffffffff;
                    /* try { // try from 004bb65c to 004bb663 has its CatchHandler @ 004bb6d4 */
  this_00 = (CSprSSBP *)(lift_new(0xa0));
                    /* try { // try from 004bb66c to 004bb677 has its CatchHandler @ 004bb6b0 */
  CSprSSBP_CSprSSBP(this_00,"",*(int *)(((unsigned char *)param_1) + 0x44));
  *(CSprSSBP **)(((unsigned char *)self) + 8) = this_00;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_CommonDialogButtons(0x3bb618UL, (void *)static_cast<void (*)(CommonDialogButtons *, CommonDialogWindowBase *)>(&CommonDialogButtons_CommonDialogButtons));
