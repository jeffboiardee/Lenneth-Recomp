#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x419080

/* bootpspScene_update() */

extern "C" long vpMain(...);

void __thiscall bootpspScene_update(bootpspScene *self)

{
  undefined *puVar1;
  void *__dest;
  long lVar2;
  char cVar3;
  size_t __n;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  Director *pDVar7;
  undefined8 uVar8;
  TitleScene *this_00;
  void *pvVar9;
  void *pvVar10;
  Lib_TaskManager *this_01;
  ulong uVar11;
  
  LiteDrawScreenFill_draw(0xffffffff);
  pDVar7 = (Director *)cocos2d_Director_getInstance();
  cocos2d_Director_setProjection(pDVar7,0);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  if (((unsigned char *)self)[0x14] == (unsigned char)0x0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x14) = 0x1;
    uVar8 = (decltype(uVar8))VpspCocosDispFrameBufferSprite_create(true);
    puVar1 = (decltype(puVar1))lift_load(&PTR_s_game_layer_00bc4868, 0, 8);
    lift_icall((void *)(**(long **)(*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x200), *(long **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),uVar8,0);
    puVar5 = (decltype(puVar5))lift_load(&PTR_singleton_00bc3060, 0, 8);
    *(undefined8 *)(puVar4 + 8) = uVar8;
    *(undefined8 *)puVar5 = uVar8;
    uVar8 = (decltype(uVar8))VpspCocosDispFrameBufferSprite_create(false);
    lift_icall((void *)(**(long **)puVar1 + 0x200), *(long **)puVar1,uVar8,0x10000);
    *(undefined8 *)(puVar5 + 8) = uVar8;
    *(undefined8 *)(puVar4 + 0x10) = uVar8;
    if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
       (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar5 = (decltype(puVar5))lift_load(&PTR_singleton_00bc21c0, 0, 8),
       iVar6 != 0)) {
      puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
      *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
      *(undefined8 *)(puVar5 + 8) = 0;
      *(undefined8 *)(puVar5 + 0x10) = 0;
      *(undefined2 *)(puVar5 + 0x18) = 0;
      *(undefined8 *)(puVar5 + 0x26) = 0;
      *(undefined8 *)(puVar5 + 0x1e) = 0;
      *(undefined8 *)(puVar5 + 0x36) = 0;
      *(undefined8 *)(puVar5 + 0x2e) = 0;
      *(undefined8 *)(puVar5 + 0x46) = 0;
      *(undefined8 *)(puVar5 + 0x3e) = 0;
      *(undefined4 *)(puVar5 + 0x4d) = 0;
      *(undefined8 *)(puVar5 + 0x60) = 0;
      *(undefined8 *)(puVar5 + 0x58) = 0;
      *(undefined8 *)(puVar5 + 0x70) = 0;
      *(undefined8 *)(puVar5 + 0x68) = 0;
      *(undefined8 *)(puVar5 + 0x80) = 0;
      *(undefined8 *)(puVar5 + 0x78) = 0;
      puVar5[0x88] = 0;
      *(undefined4 *)(puVar5 + 0x90) = 0;
      *(undefined8 *)(puVar5 + 0xb0) = 0;
      *(undefined8 *)(puVar5 + 0xa8) = 0;
      *(undefined8 *)(puVar5 + 0xc0) = 0;
      *(undefined8 *)(puVar5 + 0xb8) = 0;
      *(undefined8 *)(puVar5 + 0xd0) = 0;
      *(undefined8 *)(puVar5 + 200) = 0;
      *(undefined8 *)(puVar5 + 0xe0) = 0;
      *(undefined8 *)(puVar5 + 0xd8) = 0;
      *(undefined8 *)(puVar5 + 0xeb) = 0;
      *(undefined8 *)(puVar5 + 0xe3) = 0;
      *(undefined **)puVar5 = puVar1;
      *(undefined8 *)(puVar5 + 0x9c) = 0x43f0000043f00000;
      *(undefined8 *)(puVar5 + 0x94) = 0x43f0000043f00000;
      *(undefined8 *)(puVar5 + 0x100) = 0;
      *(undefined8 *)(puVar5 + 0xf8) = 0;
      *(undefined8 *)(puVar5 + 0x14c) = 0;
      *(undefined8 *)(puVar5 + 0x144) = 0;
      *(undefined8 *)(puVar5 + 0x130) = 0;
      *(undefined8 *)(puVar5 + 0x128) = 0;
      *(undefined8 *)(puVar5 + 0x140) = 0;
      *(undefined8 *)(puVar5 + 0x138) = 0;
      *(undefined8 *)(puVar5 + 0x110) = 0;
      *(undefined8 *)(puVar5 + 0x108) = 0;
      *(undefined8 *)(puVar5 + 0x120) = 0;
      *(undefined8 *)(puVar5 + 0x118) = 0;
      *(undefined8 *)(puVar5 + 0x154) = 0xc;
      puVar5[0x15c] = 0;
      *(undefined4 *)(puVar5 + 0x15d) = 0x101;
      *(undefined8 *)(puVar5 + 0x164) = 0;
      *(undefined8 *)(puVar5 + 0x16c) = 0;
      lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar5,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    }
    VirtualPad_setDispCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),false);
    vpMain();
    cVar3 = puVar4[0x18];
  }
  else {
    cVar3 = (*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x18];
  }
  if ((cVar3 != '\0') && (puVar4[0x18] = 0, *(int *)(puVar4 + 0x1c) == 1)) {
    this_01 = (Lib_TaskManager *)(*(Lib_TaskManager **)(((unsigned char *)self) + 8));
    this_00 = (TitleScene *)(lift_new(0x28));
                    /* try { // try from 0041918c to 0041918f has its CatchHandler @ 00419328 */
    TitleScene_TitleScene(this_00);
    fine_lib_Lib_TaskManager_addScene(this_01,1,(TaskObject *)this_00);
    lVar2 = *(long *)(((unsigned char *)self) + 8);
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self);
    pvVar9 = *(void **)(lVar2 + 8);
    pvVar10 = *(void **)(lVar2 + 0x10);
    if (pvVar10 != pvVar9) {
      uVar11 = 0;
      do {
        if (*(bootpspScene **)((long)pvVar9 + uVar11 * 8) == self) {
          if (self != (bootpspScene *)0x0) {
            lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
            pvVar9 = *(void **)(lVar2 + 8);
            pvVar10 = *(void **)(lVar2 + 0x10);
          }
          __dest = (void *)((long)pvVar9 + uVar11 * 8);
          __n = (long)pvVar10 - ((long)__dest + 8);
          if (__n != 0) {
            memmove(__dest,(void *)((long)__dest + 8),__n);
          }
          pvVar9 = *(void **)(lVar2 + 8);
          self = (bootpspScene *)0x0;
          pvVar10 = (void *)((long)__dest + ((long)__n >> 3) * 8);
          *(void **)(lVar2 + 0x10) = pvVar10;
        }
        uVar11 = uVar11 + 1;
      } while (uVar11 < (ulong)((long)pvVar10 - (long)pvVar9 >> 3));
    }
  }
  return;
}


static lift_fn_register lift_reg_bootpspScene_update(0x319080UL, (void *)static_cast<void (*)(bootpspScene *)>(&bootpspScene_update));
