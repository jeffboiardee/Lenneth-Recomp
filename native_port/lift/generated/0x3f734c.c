#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3f734c

/* fine_lib_Lib_CRIMovieManager_init(void const*, int, float, float, float, float, cocos2d::Node*,
   int) */

void __thiscall
fine_lib_Lib_CRIMovieManager_init(Lib_CRIMovieManager *self,void *param_1,int param_2,float param_3,float param_4,
          float param_5,float param_6,Node *param_7,int param_8)

{
  char cVar1;
  bool bVar2;
  long lVar3;
  undefined8 uVar4;
  long *plVar5;
  code *pcVar6;
  long lVar7;
  Sprite *this_00;
  long *plVar8;
  undefined4 in_register_00005004;
  undefined4 in_register_00005024;
  ulong uVar9;
  undefined8 local_88;
  long *local_80;
  long local_78;
  
  uVar9 = (decltype(uVar9))CONCAT44(in_register_00005024,param_4);
  lVar3 = tpidr_el0;
  local_78 = *(long *)(lVar3 + 0x28);
  plVar5 = (long *)cricocos2d_mana_Sprite_createWithPlayer();
  *(long **)self = plVar5;
  lift_icall((void *)(*plVar5 + 0x138), plVar5,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  if (param_7 == (Node *)0x0) {
    pcVar6 = (code *)(*(void **)(**(long **)((unsigned char *)self) + 0xb8));
  }
  else {
    pcVar6 = (code *)(*(void **)(**(long **)((unsigned char *)self) + 0xb8));
    uVar9 = (ulong)(uint)((*(float *)((*(unsigned char **)&PTR_singleton_00bc03a0) + 0xc) + -1.0) - param_4);
  }
  lift_fcall((unsigned long)((unsigned long)pcVar6), CONCAT44(in_register_00005004,param_3),uVar9);
  this_00 = (Sprite *)(*(Sprite **)self);
  cocos2d_Rect_Rect((Rect *)&local_88,0.0,0.0,param_5,param_6);
                    /* try { // try from 003f741c to 003f7427 has its CatchHandler @ 003f7534 */
  cricocos2d_mana_Sprite_setQuadVertices(this_00,(Rect *)&local_88);
  cricocos2d_mana_Sprite_getPlayer(*(Sprite **)self);
  plVar5 = (long *)(local_80);
  uVar4 = local_88;
  local_88 = 0;
  local_80 = (long *)0x0;
  plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
  *(undefined8 *)(((unsigned char *)self) + 8) = uVar4;
  *(long **)(((unsigned char *)self) + 0x10) = plVar5;
  if (plVar8 != (long *)0x0) {
    plVar5 = (long *)(plVar8 + 1);
    do {
      lVar7 = *plVar5;
      cVar1 = '\x01';
      bVar2 = (bool)ExclusiveMonitorPass(plVar5,0x10);
      if (bVar2) {
        *plVar5 = lVar7 + -1;
        cVar1 = ExclusiveMonitorsStatus();
      }
    } while (cVar1 != '\0');
    if (lVar7 == 0) {
      lift_icall((void *)(*plVar8 + 0x10), plVar8);
      std::__shared_weak_count::__release_weak();
    }
  }
  if (local_80 != (long *)0x0) {
    plVar5 = (long *)(local_80 + 1);
    do {
      lVar7 = *plVar5;
      cVar1 = '\x01';
      bVar2 = (bool)ExclusiveMonitorPass(plVar5,0x10);
      if (bVar2) {
        *plVar5 = lVar7 + -1;
        cVar1 = ExclusiveMonitorsStatus();
      }
    } while (cVar1 != '\0');
    if (lVar7 == 0) {
      lift_icall((void *)(*local_80 + 0x10), local_80);
      std::__shared_weak_count::__release_weak();
    }
  }
  cricocos2d_mana_Player_setData(*(void **)(((unsigned char *)self) + 8),(longlong)param_1);
  cricocos2d_mana_Player_setAudioTrack(*(Player **)(((unsigned char *)self) + 8),100);
  cricocos2d_mana_Player_setAudioVolume(*(Player **)(((unsigned char *)self) + 8),1.0);
  *(Node **)(((unsigned char *)self) + 0x18) = param_7;
  if (param_7 != (Node *)0x0) {
    lift_icall((void *)(*(long *)((unsigned char *)param_7) + 0x200), param_7,*(undefined8 *)self,param_8);
  }
  if (*(long *)(lVar3 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_init_2f734c(0x2f734cUL, (void *)static_cast<void (*)(Lib_CRIMovieManager *, void *, int, float, float, float, float, Node *, int)>(&fine_lib_Lib_CRIMovieManager_init));
