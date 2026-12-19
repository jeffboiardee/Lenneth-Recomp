#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
// update @ 0x852f40

/* cocos2d_Scheduler_update(float) */

void __thiscall cocos2d_Scheduler_update__0x852f40(Scheduler *self,float param_1)

{
  long lVar1;
  float fVar2;
  long lVar3;
  _listEntry *p_Var4;
  Timer *this_00;
  long *plVar5;
  long *plVar6;
  code *pcVar7;
  long lVar8;
  long *plVar9;
  _listEntry *p_Var10;
  float local_60;
  undefined4 uStack_5c;
  long *local_58;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x41) = 0x1;
  lVar8 = *(long *)(((unsigned char *)self) + 0x10);
  fVar2 = *(float *)(((unsigned char *)self) + 0xc) * param_1;
  if (*(float *)(((unsigned char *)self) + 0xc) == 1.0) {
    fVar2 = param_1;
  }
  while (lVar3 = lVar8, lVar3 != 0) {
    lVar8 = *(long *)(lVar3 + 8);
    if ((*(char *)(lVar3 + 0x4c) == '\0') && (*(char *)(lVar3 + 0x4d) == '\0')) {
      plVar9 = (long *)(*(long **)(lVar3 + 0x30));
      if (plVar9 == (long *)0x0) goto LAB_00853188;
      local_60 = fVar2;
      lift_icall((void *)(*plVar9 + 0x30), plVar9,&local_60);
    }
  }
  lVar8 = *(long *)(((unsigned char *)self) + 0x18);
  while (lVar3 = lVar8, lVar3 != 0) {
    lVar8 = *(long *)(lVar3 + 8);
    if ((*(char *)(lVar3 + 0x4c) == '\0') && (*(char *)(lVar3 + 0x4d) == '\0')) {
      plVar9 = (long *)(*(long **)(lVar3 + 0x30));
      if (plVar9 == (long *)0x0) goto LAB_00853188;
      local_60 = fVar2;
      lift_icall((void *)(*plVar9 + 0x30), plVar9,&local_60);
    }
  }
  lVar8 = *(long *)(((unsigned char *)self) + 0x20);
  while (lVar3 = lVar8, lVar3 != 0) {
    lVar8 = *(long *)(lVar3 + 8);
    if ((*(char *)(lVar3 + 0x4c) == '\0') && (*(char *)(lVar3 + 0x4d) == '\0')) {
      plVar9 = (long *)(*(long **)(lVar3 + 0x30));
      if (plVar9 == (long *)0x0) {
LAB_00853188:
        local_60 = fVar2;
                    /* WARNING: Subroutine does not return */
        FUN_0040ea94();
      }
      local_60 = fVar2;
      lift_icall((void *)(*plVar9 + 0x30), plVar9,&local_60);
    }
  }
  for (plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x30)); plVar9 != (long *)0x0; plVar9 = (long *)plVar9[7]) {
    while( true ) {
      *(long **)(((unsigned char *)self) + 0x38) = plVar9;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x40) = 0x0;
      if (*(char *)((long)plVar9 + 0x21) != '\0') break;
      plVar6 = (long *)*plVar9;
      *(undefined4 *)(plVar9 + 2) = 0;
      if (0 < *plVar6) {
        lVar8 = 0;
        do {
          this_00 = (Timer *)(*(Timer **)(plVar6[2] + lVar8 * 8));
          *(undefined1 *)(plVar9 + 4) = 0;
          plVar9[3] = (long)this_00;
          cocos2d_Timer_update(this_00,fVar2);
          if ((char)plVar9[4] != '\0') {
            cocos2d_Ref_release((Ref *)plVar9[3]);
          }
          plVar6 = (long *)*plVar9;
          plVar9[3] = 0;
          lVar8 = (long)(int)(intptr_t)plVar9[2] + 1;
          *(int *)(plVar9 + 2) = (int)lVar8;
        } while (lVar8 < *plVar6);
      }
      plVar9 = (long *)plVar9[7];
      if ((((byte *)self)[0x40] != (byte)0x0) && (**(long **)*(_hashSelectorEntry **)(((unsigned char *)self) + 0x38) == 0))
      {
        cocos2d_Scheduler_removeHashElement(self,*(_hashSelectorEntry **)(((unsigned char *)self) + 0x38));
      }
      if (plVar9 == (long *)0x0) goto LAB_00852fa8;
    }
  }
LAB_00852fa8:
  p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)self) + 0x10));
  while (p_Var4 = p_Var10, p_Var4 != (_listEntry *)0x0) {
    p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)p_Var4) + 8));
    if (((unsigned char *)p_Var4)[0x4d] != (unsigned char)0x0) {
      cocos2d_Scheduler_removeUpdateFromHash(self,p_Var4);
    }
  }
  p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)self) + 0x18));
  while (p_Var4 = p_Var10, p_Var4 != (_listEntry *)0x0) {
    p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)p_Var4) + 8));
    if (((unsigned char *)p_Var4)[0x4d] != (unsigned char)0x0) {
      cocos2d_Scheduler_removeUpdateFromHash(self,p_Var4);
    }
  }
  p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)self) + 0x20));
  while (p_Var4 = p_Var10, p_Var4 != (_listEntry *)0x0) {
    p_Var10 = (_listEntry *)(*(_listEntry **)(((unsigned char *)p_Var4) + 8));
    if (((unsigned char *)p_Var4)[0x4d] != (unsigned char)0x0) {
      cocos2d_Scheduler_removeUpdateFromHash(self,p_Var4);
    }
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x41) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  if (*(long *)(((unsigned char *)self) + 0x48) != *(long *)(((unsigned char *)self) + 0x50)) {
    std::mutex::lock();
    ((std::vector<std::function<void()>> *)(&local_60))->vector((void *)(((unsigned char *)self) + 0x48));
    plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x48));
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x50));
joined_r0x008531c8:
    if (plVar6 != plVar9) {
      plVar5 = (long *)plVar6[-2];
      plVar6 = (long *)(plVar6 + -6);
      if (plVar6 != plVar5) goto code_r0x008531f4;
      pcVar7 = (code *)(*(void **)(*plVar5 + 0x20));
      goto LAB_008531d8;
    }
    *(long **)(((unsigned char *)self) + 0x50) = plVar9;
    std::mutex::unlock();
    plVar6 = (long *)(local_58);
    plVar9 = (long *)CONCAT44(uStack_5c,local_60);
    if (plVar9 != local_58) {
      do {
        if ((long *)plVar9[4] == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
                    /* try { // try from 008532c4 to 008532c7 has its CatchHandler @ 008532cc */
          FUN_0040ea94();
        }
                    /* try { // try from 0085322c to 0085322f has its CatchHandler @ 008532d0 */
        lift_icall((void *)(*(long *)plVar9[4] + 0x30), plVar9[4]);
        plVar9 = (long *)(plVar9 + 6);
      } while (plVar6 != plVar9);
      plVar9 = (long *)CONCAT44(uStack_5c,local_60);
    }
    if (plVar9 != (long *)0x0) {
      plVar6 = (long *)(plVar9);
      plVar5 = (long *)(local_58);
      if (local_58 != plVar9) {
        do {
          plVar6 = (long *)plVar5[-2];
          plVar5 = (long *)(plVar5 + -6);
          if (plVar5 == plVar6) {
            pcVar7 = (code *)(*(void **)(*plVar6 + 0x20));
LAB_00853260:
            lift_fcall((unsigned long)((unsigned long)pcVar7));
          }
          else if (plVar6 != (long *)0x0) {
            pcVar7 = (code *)(*(void **)(*plVar6 + 0x28));
            goto LAB_00853260;
          }
        } while (plVar9 != plVar5);
        plVar6 = (long *)CONCAT44(uStack_5c,local_60);
      }
      local_58 = (long *)(plVar9);
      lift_delete(plVar6);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
code_r0x008531f4:
  if (plVar5 != (long *)0x0) {
    pcVar7 = (code *)(*(void **)(*plVar5 + 0x28));
LAB_008531d8:
    lift_fcall((unsigned long)((unsigned long)pcVar7));
  }
  goto joined_r0x008531c8;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_update(0x752f40UL, (void *)static_cast<void (*)(Scheduler *, float)>(&cocos2d_Scheduler_update__0x852f40));
