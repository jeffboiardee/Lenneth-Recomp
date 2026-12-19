#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x6eb4cc

/* Title_Action() */

extern "C" void Title_Action(void)

{
  undefined *puVar1;
  code *pcVar2;
  undefined8 *puVar3;
  int iVar4;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  iVar4 = 0x90;
  puVar3 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_pActionHead_00bc1d20, 0, 8));
  pcVar2 = (code *)*puVar3;
  while( true ) {
    if (pcVar2 != (void *)0x0) {
      if (puVar1[0x18] != '\0') {
        return;
      }
      lift_fcall((unsigned long)((unsigned long)pcVar2), puVar3);
    }
    iVar4 = iVar4 + -1;
    puVar3 = (undefined8 *)(puVar3 + 0x28);
    if (iVar4 == 0) break;
    pcVar2 = (code *)*puVar3;
  }
  return;
}


static lift_fn_register lift_reg_Title_Action(0x5eb4ccUL, (void *)static_cast<void (*)()>(&Title_Action));
