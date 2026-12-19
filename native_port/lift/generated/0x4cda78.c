#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// newCharData @ 0x4cda78

/* FontCharManager_newCharData() */

void __thiscall FontCharManager_newCharData(FontCharManager *self)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 *puVar3;
  CHAR_DATA *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  local_30 = (CHAR_DATA *)(lift_new(0xc0));
  *(undefined8 *)(((unsigned char *)local_30) + 8) = 0;
  *(undefined8 *)local_30 = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)local_30) + 0xb0) = 0;
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x10)) {
    puVar3 = (undefined8 *)(puVar1 + 1);
    *puVar1 = (undefined8)(local_30);
    *(undefined8 **)(((unsigned char *)self) + 8) = puVar3;
  }
  else {
    lift_vector_push_back<CHAR_DATA*>((void
                *)self,&local_30);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FontCharManager_newCharData(0x3cda78UL, (void *)static_cast<void (*)(FontCharManager *)>(&FontCharManager_newCharData));
