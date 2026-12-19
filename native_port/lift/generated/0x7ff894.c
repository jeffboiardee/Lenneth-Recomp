#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChildByName @ 0x7ff894

/* cocos2d_Node_getChildByName(lift_string const&) const */

long __thiscall cocos2d_Node_getChildByName(Node *self,void *param_1)

{
  size_t __n;
  ulong uVar1;
  void *pbVar2;
  long *plVar3;
  long lVar4;
  int iVar5;
  long lVar6;
  void *__s1;
  long lVar7;
  long *plVar8;
  ulong uVar9;
  __murmur2_or_cityhash<unsigned long,64ul> a_Stack_60 [8];
  long local_58;
  
  lVar4 = tpidr_el0;
  local_58 = *(long *)(lVar4 + 0x28);
  uVar1 = *(ulong *)((char *)param_1 + 8);
  pbVar2 = (void *)(*(void **)((char *)param_1 + 0x10));
  if (((byte)*(byte *)param_1 & 1) == 0) {
    pbVar2 = (void *)((char *)param_1 + 1);
    uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
  }
                    /* try { // try from 007ff8dc to 007ff8e3 has its CatchHandler @ 007ff9ac */
  lVar6 = std::__murmur2_or_cityhash<unsigned long,64ul>::operator()
                    (a_Stack_60,pbVar2,uVar1);
  plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x160));
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x168));
  if (plVar8 != plVar3) {
    pbVar2 = (void *)((char *)param_1 + 1);
    uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
    if (((byte)*(byte *)param_1 & 1) != 0) {
      pbVar2 = (void *)(*(void **)((char *)param_1 + 0x10));
      uVar1 = *(ulong *)((char *)param_1 + 8);
    }
    do {
      lVar7 = *plVar8;
      if (*(long *)(lVar7 + 0x1a8) == lVar6) {
        if ((*(byte *)(lVar7 + 400) & 1) == 0) {
          uVar9 = (ulong)(*(byte *)(lVar7 + 400) >> 1);
          __s1 = (void *)(lVar7 + 0x191);
        }
        else {
          uVar9 = *(ulong *)(lVar7 + 0x198);
          __s1 = *(void **)(lVar7 + 0x1a0);
        }
        __n = uVar1;
        if (uVar9 <= uVar1) {
          __n = uVar9;
        }
        if (__n == 0) {
          if (uVar9 == uVar1) goto LAB_007ff978;
        }
        else {
          iVar5 = memcmp(__s1,pbVar2,__n);
          if ((uVar9 == uVar1) && (iVar5 == 0)) goto LAB_007ff978;
        }
      }
      plVar8 = (long *)(plVar8 + 1);
    } while (plVar3 != plVar8);
  }
  lVar7 = 0;
LAB_007ff978:
  if (*(long *)(lVar4 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar7;
}


static lift_fn_register lift_reg_cocos2d_Node_getChildByName(0x6ff894UL, (void *)static_cast<long (*)(Node *, void *)>(&cocos2d_Node_getChildByName));
