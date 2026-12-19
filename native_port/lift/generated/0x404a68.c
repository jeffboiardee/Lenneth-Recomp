#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getTexture @ 0x404a68

/* ss_ResourceManager_getTexture(char const*, char const*) */

void __thiscall ss_ResourceManager_getTexture(ResourceManager *self,char *param_1,char *param_2)

{
  long lVar1;
  ResourceManager *pRVar2;
  void **pp_Var3;
  long lVar4;
    alignas(8) unsigned char frame_58[0x18];
  __tree_end_node *p_Stack_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_string_lift_string(((lift_string *)frame_58),param_1);
                    /* try { // try from 00404a9c to 00404ac3 has its CatchHandler @ 00404b34 */
  pRVar2 = (ResourceManager *)
           lift_tree_find((void
                       *)(((unsigned char *)self) + 0x10),(void *)((lift_string *)frame_58));
  if ((void *)(((unsigned char *)self) + 0x18) == (void *)pRVar2) {
    lVar4 = 0;
  }
  else {
    pp_Var3 = lift_tree_find_equal((void
                          *)(((unsigned char *)self) + 0x10),&p_Stack_40,(void *)((lift_string *)frame_58));
    if (*pp_Var3 == (void *)0x0) {
                    /* try { // try from 00404b28 to 00404b33 has its CatchHandler @ 00404b34 */
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
    lVar4 = *(long *)((char *)*pp_Var3 + 0x38);
  }
  if (((byte)((unsigned char *)frame_58)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_58 + 0x10))));
  }
  CellCache_getTexture(*(CellCache **)(lVar4 + 0x20),*(ProjectData **)(lVar4 + 8),param_2);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_getTexture(0x304a68UL, (void *)static_cast<void (*)(ResourceManager *, char *, char *)>(&ss_ResourceManager_getTexture));
