#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initMatrixStack @ 0x83c354

/* cocos2d_Director_initMatrixStack() */

void __thiscall cocos2d_Director_initMatrixStack__0x83c354(Director *self)

{
  long lVar1;
  long lVar2;
  Mat4 *pMVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  
  lVar4 = *(long *)(((unsigned char *)self) + 0x38);
  while (lVar4 != 0) {
    uVar5 = (lVar4 + *(long *)(((unsigned char *)self) + 0x30)) - 1;
    cocos2d_Mat4_dtor((Mat4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x18) + (uVar5 >> 3 & 0x1ffffffffffffff8)) +
                        (uVar5 & 0x3f) * 0x40));
    lVar1 = *(long *)(((unsigned char *)self) + 0x38);
    lVar2 = *(long *)(((unsigned char *)self) + 0x20) - *(long *)(((unsigned char *)self) + 0x18);
    lVar4 = lVar1 + -1;
    lVar6 = 0;
    if (lVar2 != 0) {
      lVar6 = lVar2 * 8 + -1;
    }
    *(long *)(((unsigned char *)self) + 0x38) = lVar4;
    if (0x7f < (lVar6 - (lVar1 + *(long *)(((unsigned char *)self) + 0x30))) + 1U) {
      lift_delete(*(void **)(*(long *)(((unsigned char *)self) + 0x20) + -8));
      lVar4 = *(long *)(((unsigned char *)self) + 0x38);
      *(long *)(((unsigned char *)self) + 0x20) = *(long *)(((unsigned char *)self) + 0x20) + -8;
    }
  }
  lVar4 = *(long *)(((unsigned char *)self) + 0x68);
  while (lVar4 != 0) {
    uVar5 = (lVar4 + *(long *)(((unsigned char *)self) + 0x60)) - 1;
    cocos2d_Mat4_dtor((Mat4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x48) + (uVar5 >> 3 & 0x1ffffffffffffff8)) +
                        (uVar5 & 0x3f) * 0x40));
    lVar1 = *(long *)(((unsigned char *)self) + 0x68);
    lVar2 = *(long *)(((unsigned char *)self) + 0x50) - *(long *)(((unsigned char *)self) + 0x48);
    lVar4 = lVar1 + -1;
    lVar6 = 0;
    if (lVar2 != 0) {
      lVar6 = lVar2 * 8 + -1;
    }
    *(long *)(((unsigned char *)self) + 0x68) = lVar4;
    if (0x7f < (lVar6 - (lVar1 + *(long *)(((unsigned char *)self) + 0x60))) + 1U) {
      lift_delete(*(void **)(*(long *)(((unsigned char *)self) + 0x50) + -8));
      lVar4 = *(long *)(((unsigned char *)self) + 0x68);
      *(long *)(((unsigned char *)self) + 0x50) = *(long *)(((unsigned char *)self) + 0x50) + -8;
    }
  }
  lVar4 = *(long *)(((unsigned char *)self) + 0x98);
  while (lVar4 != 0) {
    uVar5 = (lVar4 + *(long *)(((unsigned char *)self) + 0x90)) - 1;
    cocos2d_Mat4_dtor((Mat4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x78) + (uVar5 >> 3 & 0x1ffffffffffffff8)) +
                        (uVar5 & 0x3f) * 0x40));
    lVar1 = *(long *)(((unsigned char *)self) + 0x98);
    lVar2 = *(long *)(((unsigned char *)self) + 0x80) - *(long *)(((unsigned char *)self) + 0x78);
    lVar4 = lVar1 + -1;
    lVar6 = 0;
    if (lVar2 != 0) {
      lVar6 = lVar2 * 8 + -1;
    }
    *(long *)(((unsigned char *)self) + 0x98) = lVar4;
    if (0x7f < (lVar6 - (lVar1 + *(long *)(((unsigned char *)self) + 0x90))) + 1U) {
      lift_delete(*(void **)(*(long *)(((unsigned char *)self) + 0x80) + -8));
      lVar4 = *(long *)(((unsigned char *)self) + 0x98);
      *(long *)(((unsigned char *)self) + 0x80) = *(long *)(((unsigned char *)self) + 0x80) + -8;
    }
  }
  lVar4 = *(long *)(((unsigned char *)self) + 0x18);
  lVar6 = *(long *)(((unsigned char *)self) + 0x20);
  uVar5 = 0;
  if (lVar6 - lVar4 != 0) {
    uVar5 = (lVar6 - lVar4) * 8 - 1;
  }
  uVar7 = *(long *)(((unsigned char *)self) + 0x38) + *(long *)(((unsigned char *)self) + 0x30);
  if (uVar5 == uVar7) {
    std::deque<cocos2d::Mat4,std::allocator<cocos2d::Mat4>>::__add_back_capacity
              ((void *)(((unsigned char *)self) + 0x10));
    lVar4 = *(long *)(((unsigned char *)self) + 0x18);
    lVar6 = *(long *)(((unsigned char *)self) + 0x20);
    uVar7 = *(long *)(((unsigned char *)self) + 0x30) + *(long *)(((unsigned char *)self) + 0x38);
  }
  if (lVar6 == lVar4) {
    pMVar3 = (Mat4 *)0x0;
  }
  else {
    pMVar3 = (Mat4 *)(*(long *)(lVar4 + (uVar7 >> 3 & 0x1ffffffffffffff8)) + (uVar7 & 0x3f) * 0x40);
  }
  cocos2d_Mat4_Mat4(pMVar3,(Mat4 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8));
  lVar4 = *(long *)(((unsigned char *)self) + 0x48);
  lVar6 = *(long *)(((unsigned char *)self) + 0x50);
  uVar5 = 0;
  if (lVar6 - lVar4 != 0) {
    uVar5 = (lVar6 - lVar4) * 8 - 1;
  }
  uVar7 = *(long *)(((unsigned char *)self) + 0x68) + *(long *)(((unsigned char *)self) + 0x60);
  *(long *)(((unsigned char *)self) + 0x38) = *(long *)(((unsigned char *)self) + 0x38) + 1;
  if (uVar5 == uVar7) {
    std::deque<cocos2d::Mat4,std::allocator<cocos2d::Mat4>>::__add_back_capacity
              ((void *)(((unsigned char *)self) + 0x40));
    lVar4 = *(long *)(((unsigned char *)self) + 0x48);
    lVar6 = *(long *)(((unsigned char *)self) + 0x50);
    uVar7 = *(long *)(((unsigned char *)self) + 0x60) + *(long *)(((unsigned char *)self) + 0x68);
  }
  if (lVar6 == lVar4) {
    pMVar3 = (Mat4 *)0x0;
  }
  else {
    pMVar3 = (Mat4 *)(*(long *)(lVar4 + (uVar7 >> 3 & 0x1ffffffffffffff8)) + (uVar7 & 0x3f) * 0x40);
  }
  cocos2d_Mat4_Mat4(pMVar3,(Mat4 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8));
  lVar4 = *(long *)(((unsigned char *)self) + 0x78);
  lVar6 = *(long *)(((unsigned char *)self) + 0x80);
  uVar5 = 0;
  if (lVar6 - lVar4 != 0) {
    uVar5 = (lVar6 - lVar4) * 8 - 1;
  }
  uVar7 = *(long *)(((unsigned char *)self) + 0x98) + *(long *)(((unsigned char *)self) + 0x90);
  *(long *)(((unsigned char *)self) + 0x68) = *(long *)(((unsigned char *)self) + 0x68) + 1;
  if (uVar5 == uVar7) {
    std::deque<cocos2d::Mat4,std::allocator<cocos2d::Mat4>>::__add_back_capacity
              ((void *)(((unsigned char *)self) + 0x70));
    lVar4 = *(long *)(((unsigned char *)self) + 0x78);
    lVar6 = *(long *)(((unsigned char *)self) + 0x80);
    uVar7 = *(long *)(((unsigned char *)self) + 0x90) + *(long *)(((unsigned char *)self) + 0x98);
  }
  if (lVar6 == lVar4) {
    pMVar3 = (Mat4 *)0x0;
  }
  else {
    pMVar3 = (Mat4 *)(*(long *)(lVar4 + (uVar7 >> 3 & 0x1ffffffffffffff8)) + (uVar7 & 0x3f) * 0x40);
  }
  cocos2d_Mat4_Mat4(pMVar3,(Mat4 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8));
  *(long *)(((unsigned char *)self) + 0x98) = *(long *)(((unsigned char *)self) + 0x98) + 1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_initMatrixStack__0x83c354(0x73c354UL, reinterpret_cast<void *>(&cocos2d_Director_initMatrixStack__0x83c354));
