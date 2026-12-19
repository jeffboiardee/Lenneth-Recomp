#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawScene @ 0x83ca04

/* cocos2d_Director_drawScene() */

void __thiscall cocos2d_Director_drawScene__0x83ca04(Director *self)

{
  ulong uVar1;
  long lVar2;
  Mat4 *this_00;
  long *plVar3;
  ulong uVar4;
  long lVar5;
  ulong uVar6;
  long lVar7;
  float fVar8;
  
  lVar2 = std::chrono::steady_clock::now().time_since_epoch().count();
  if (((unsigned char *)self)[0x178] == (unsigned char)0x0) {
    fVar8 = (float)((lVar2 - *(long *)(((unsigned char *)self) + 0x170)) / 1000) / 1e+06;
    if (fVar8 <= 0.0) {
      fVar8 = 0.0;
    }
  }
  else {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x178) = 0x0;
    fVar8 = 0.0;
  }
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0xf0));
  *(float *)(((unsigned char *)self) + 0xe8) = fVar8;
  *(long *)(((unsigned char *)self) + 0x170) = lVar2;
  if (plVar3 != (long *)0x0) {
    lift_icall((void *)(*plVar3 + 0x40), plVar3);
  }
  if (((unsigned char *)self)[0x130] == (unsigned char)0x0) {
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 0xd0));
    cocos2d_Scheduler_update(*(Scheduler **)(((unsigned char *)self) + 0xa0),*(float *)(((unsigned char *)self) + 0xe8));
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 0xd8));
  }
  cocos2d_Renderer_clear(*(Renderer **)(((unsigned char *)self) + 0x198));
  cocos2d_experimental_FrameBuffer_clearAllFBOs();
  if (*(long *)(((unsigned char *)self) + 0x148) != 0) {
    cocos2d_Director_setNextScene(self);
  }
  lVar2 = *(long *)(((unsigned char *)self) + 0x18);
  lVar5 = *(long *)(((unsigned char *)self) + 0x20);
  uVar4 = *(long *)(((unsigned char *)self) + 0x30) + *(long *)(((unsigned char *)self) + 0x38);
  uVar6 = uVar4 - 1;
  lVar7 = *(long *)(lVar2 + (uVar6 >> 3 & 0x1ffffffffffffff8));
  uVar1 = 0;
  if (lVar5 - lVar2 != 0) {
    uVar1 = (lVar5 - lVar2) * 8 - 1;
  }
  if (uVar1 == uVar4) {
    std::deque<cocos2d::Mat4,std::allocator<cocos2d::Mat4>>::__add_back_capacity
              ((void *)(((unsigned char *)self) + 0x10));
    lVar2 = *(long *)(((unsigned char *)self) + 0x18);
    lVar5 = *(long *)(((unsigned char *)self) + 0x20);
    uVar4 = *(long *)(((unsigned char *)self) + 0x30) + *(long *)(((unsigned char *)self) + 0x38);
  }
  if (lVar5 == lVar2) {
    this_00 = (Mat4 *)0x0;
  }
  else {
    this_00 = (Mat4 *)(*(long *)(lVar2 + (uVar4 >> 3 & 0x1ffffffffffffff8)) + (uVar4 & 0x3f) * 0x40)
    ;
  }
  cocos2d_Mat4_Mat4(this_00,(Mat4 *)(lVar7 + (uVar6 & 0x3f) * 0x40));
  *(long *)(((unsigned char *)self) + 0x38) = *(long *)(((unsigned char *)self) + 0x38) + 1;
  if (*(long *)(((unsigned char *)self) + 0x140) != 0) {
    lVar2 = *(long *)(((unsigned char *)self) + 0x198);
    *(undefined8 *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar2) = 0;
    *(undefined8 *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar2) = 0;
    cocos2d_GLView_renderScene(*(GLView **)(((unsigned char *)self) + 0xf0),*(Scene **)(((unsigned char *)self) + 0x140),
                        *(Renderer **)(((unsigned char *)self) + 0x198));
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 200));
  }
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 400));
  if (plVar3 != (long *)0x0) {
    lift_icall((void *)(*plVar3 + 0x348), plVar3,*(undefined8 *)(((unsigned char *)self) + 0x198),lift_load(&PTR_IDENTITY_00bc2df0, 0, 8),0);
  }
  if (((unsigned char *)self)[0x109] != (unsigned char)0x0) {
    cocos2d_Director_showStats();
  }
  cocos2d_Renderer_render(*(Renderer **)(((unsigned char *)self) + 0x198));
  cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 0xc0));
  uVar4 = (*(long *)(((unsigned char *)self) + 0x38) + *(long *)(((unsigned char *)self) + 0x30)) - 1;
  cocos2d_Mat4_dtor((Mat4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x18) + (uVar4 >> 3 & 0x1ffffffffffffff8)) +
                      (uVar4 & 0x3f) * 0x40));
  lVar5 = *(long *)(((unsigned char *)self) + 0x38);
  lVar7 = *(long *)(((unsigned char *)self) + 0x20) - *(long *)(((unsigned char *)self) + 0x18);
  lVar2 = 0;
  if (lVar7 != 0) {
    lVar2 = lVar7 * 8 + -1;
  }
  *(long *)(((unsigned char *)self) + 0x38) = lVar5 + -1;
  if (0x7f < (lVar2 - (lVar5 + *(long *)(((unsigned char *)self) + 0x30))) + 1U) {
    lift_delete(*(void **)(*(long *)(((unsigned char *)self) + 0x20) + -8));
    *(long *)(((unsigned char *)self) + 0x20) = *(long *)(((unsigned char *)self) + 0x20) + -8;
  }
  *(int *)(((unsigned char *)self) + 0x134) = *(int *)(((unsigned char *)self) + 0x134) + 1;
  if (*(long **)(((unsigned char *)self) + 0xf0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xf0) + 0x20), *(long **)(((unsigned char *)self) + 0xf0));
  }
  if (((unsigned char *)self)[0x109] != (unsigned char)0x0) {
    lVar2 = std::chrono::steady_clock::now().time_since_epoch().count();
    DAT_00d875f0 = DAT_00d875f0 * 0.9 +
                   ((float)((lVar2 - *(long *)(((unsigned char *)self) + 0x170)) / 1000) / 1e+06) * 0.1;
    *(float *)(((unsigned char *)self) + 0x138) = lift_load(&DAT_00d875f0, 0, 8);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_drawScene(0x73ca04UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_drawScene__0x83ca04));
