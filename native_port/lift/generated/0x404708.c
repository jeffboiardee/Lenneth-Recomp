#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// removeData @ 0x404708

/* ss_ResourceManager_removeData(lift_string const&) */

void __thiscall ss_ResourceManager_removeData(ResourceManager *self,void *param_1)

{
  void
  *this_00;
  long lVar1;
  ResourceManager *pRVar2;
  void **pp_Var3;
  long *plVar4;
  void *p_Var5;
  long *plVar6;
  void *p_Var7;
  long lVar8;
  __tree_end_node *p_Stack_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  this_00 = (void
             *)(((unsigned char *)self) + 0x10);
  pRVar2 = (ResourceManager *)
           lift_tree_find(this_00,param_1);
  if ((void *)(((unsigned char *)self) + 0x18) != (void *)pRVar2) {
    pp_Var3 = lift_tree_find_equal(this_00,&p_Stack_50,param_1);
    if (*pp_Var3 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
    plVar4 = (long *)(*(long **)((char *)*pp_Var3 + 0x38));
    if (plVar4 != (long *)0x0) {
      lift_icall((void *)(*plVar4 + 8), (void *)plVar4);
    }
  }
  p_Var5 = (void *)
           lift_tree_find(this_00,param_1);
  if (((unsigned char *)self) + 0x18 != (unsigned char *)p_Var5) {
    plVar4 = (long *)(*(long **)((char *)p_Var5 + 8));
    if (*(long **)((char *)p_Var5 + 8) == (long *)0x0) {
      p_Var7 = (void *)((char *)p_Var5 + 0x10);
      plVar6 = (long *)(*(long **)p_Var7);
      if ((void *)*plVar6 != p_Var5) {
        do {
          lVar8 = *(long *)p_Var7;
          p_Var7 = (void *)(lVar8 + 0x10);
          plVar6 = (long *)(*(long **)p_Var7);
        } while (*plVar6 != lVar8);
      }
    }
    else {
      do {
        plVar6 = (long *)(plVar4);
        plVar4 = (long *)*plVar6;
      } while ((long *)*plVar6 != (long *)0x0);
    }
    if (*(void **)this_00 == p_Var5) {
      *(long **)this_00 = plVar6;
    }
    *(long *)(((unsigned char *)self) + 0x20) = *(long *)(((unsigned char *)self) + 0x20) + -1;
    lift_tree_remove(*(void **)(((unsigned char *)self) + 0x18),p_Var5);
    if (((byte)((unsigned char *)p_Var5)[0x20] & 1) != 0) {
      lift_delete(*(void **)((char *)p_Var5 + 0x30));
    }
    lift_delete(p_Var5);
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_removeData(0x304708UL, (void *)static_cast<void (*)(ResourceManager *, void *)>(&ss_ResourceManager_removeData));
