#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// changeTexture @ 0x404848

/* ss_ResourceManager_changeTexture(char const*, char const*, cocos2d::Texture2D*) */

uint __thiscall
ss_ResourceManager_changeTexture(ResourceManager *self,char *param_1,char *param_2,Texture2D *param_3)

{
  long lVar1;
  uint uVar2;
  ResourceManager *pRVar3;
  void **pp_Var4;
  long lVar5;
    alignas(8) unsigned char frame_68[0x18];
  __tree_end_node *p_Stack_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  lift_string_lift_string(((lift_string *)frame_68),param_1);
                    /* try { // try from 00404884 to 004048ab has its CatchHandler @ 00404928 */
  pRVar3 = (ResourceManager *)
           lift_tree_find((void
                       *)(((unsigned char *)self) + 0x10),(void *)((lift_string *)frame_68));
  if ((void *)(((unsigned char *)self) + 0x18) == (void *)pRVar3) {
    lVar5 = 0;
  }
  else {
    pp_Var4 = lift_tree_find_equal((void
                          *)(((unsigned char *)self) + 0x10),&p_Stack_50,(void *)((lift_string *)frame_68));
    if (*pp_Var4 == (void *)0x0) {
                    /* try { // try from 0040491c to 00404927 has its CatchHandler @ 00404928 */
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
    lVar5 = *(long *)((char *)*pp_Var4 + 0x38);
  }
  if (((byte)((unsigned char *)frame_68)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_68 + 0x10))));
  }
  uVar2 = (decltype(uVar2))CellCache_setCellRefTexture(*(CellCache **)(lVar5 + 0x20),*(ProjectData **)(lVar5 + 8),param_2,param_3);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2 & 1;
}


static lift_fn_register lift_reg_ss_ResourceManager_changeTexture(0x304848UL, (void *)static_cast<uint (*)(ResourceManager *, char *, char *, Texture2D *)>(&ss_ResourceManager_changeTexture));
