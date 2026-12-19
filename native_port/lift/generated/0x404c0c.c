#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getMaxFrame @ 0x404c0c

/* ss_ResourceManager_getMaxFrame(lift_string const&, lift_string const&) */

void __thiscall
ss_ResourceManager_getMaxFrame(ResourceManager *self,void *param_1,void *param_2)

{
  long lVar1;
  void **pp_Var2;
  void *pbVar3;
  long lVar4;
  __tree_end_node *local_50 [2];
  void *local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_tree_find((void
              *)(((unsigned char *)self) + 0x10),param_1);
  pp_Var2 = lift_tree_find_equal((void
                        *)(((unsigned char *)self) + 0x10),local_50,param_1);
  if (*pp_Var2 != (void *)0x0) {
    pp_Var2 = lift_tree_find_equal(*(void
                           **)(*(long *)((char *)*pp_Var2 + 0x38) + 0x28),local_50,param_2);
    if (*pp_Var2 != (void *)0x0) {
      lVar4 = *(long *)((char *)*pp_Var2 + 0x38);
      if (lVar4 == 0) {
        pbVar3 = (void *)(*(void **)((char *)param_2 + 0x10));
        if (((byte)*(byte *)param_2 & 1) == 0) {
          pbVar3 = (void *)((char *)param_2 + 1);
        }
        cocos2d_StringUtils_format("Not found animation > anime=%s",local_50,pbVar3);
        if (((byte)(uintptr_t)local_50[0] & 1) != 0) {
          lift_delete(local_40);
        }
      }
      if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  }
                    /* WARNING: Subroutine does not return */
  FUN_003ea158("map::at:  key not found");
}


static lift_fn_register lift_reg_ss_ResourceManager_getMaxFrame(0x304c0cUL, (void *)static_cast<void (*)(ResourceManager *, void *, void *)>(&ss_ResourceManager_getMaxFrame));
