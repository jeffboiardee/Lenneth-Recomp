#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getData @ 0x403a40

/* ss_ResourceManager_getData(lift_string const&) */

unsigned long __thiscall ss_ResourceManager_getData(ResourceManager *self,void *param_1)

{
  long lVar1;
  ResourceManager *pRVar2;
  void **pp_Var3;
  undefined8 uVar4;
  __tree_end_node *p_Stack_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  pRVar2 = (ResourceManager *)
           lift_tree_find((void
                       *)(((unsigned char *)self) + 0x10),param_1);
  if ((void *)(((unsigned char *)self) + 0x18) == (void *)pRVar2) {
    uVar4 = 0;
  }
  else {
    pp_Var3 = lift_tree_find_equal((void
                          *)(((unsigned char *)self) + 0x10),&p_Stack_40,param_1);
    if (*pp_Var3 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
    uVar4 = *(undefined8 *)((char *)*pp_Var3 + 0x38);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4;
}


static lift_fn_register lift_reg_ss_ResourceManager_getData(0x303a40UL, (void *)static_cast<unsigned long (*)(ResourceManager *, void *)>(&ss_ResourceManager_getData));
