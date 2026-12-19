#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AutoreleasePool @ 0x8376c0

/* lift_c_cocos2d_AutoreleasePool_AutoreleasePool(lift_string const&) */

void __thiscall
cocos2d_AutoreleasePool_AutoreleasePool(AutoreleasePool *self,void *param_1) LIFT_C_LABEL("cocos2d_AutoreleasePool_AutoreleasePool");
/* lift_c_cocos2d_AutoreleasePool_AutoreleasePool(lift_string const&) */

void __thiscall
cocos2d_AutoreleasePool_AutoreleasePool(AutoreleasePool *self,void *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  void *pvVar3;
  void *this_00;
  void *pvVar4;
  long lVar5;
  AutoreleasePool *local_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
                    /* try { // try from 008376f8 to 008376ff has its CatchHandler @ 008377bc */
  lift_string_basic_string((lift_string *)
               (((unsigned char *)self) + 0x18),param_1);
  pvVar4 = *(void **)self;
  if ((ulong)(*(long *)(((unsigned char *)self) + 0x10) - (long)pvVar4 >> 3) < 0x96) {
    lVar5 = *(long *)(((unsigned char *)self) + 8);
                    /* try { // try from 0083771c to 0083778b has its CatchHandler @ 008377cc */
    pvVar3 = (decltype(pvVar3))lift_new(0x4b0);
    lVar5 = lVar5 - (long)pvVar4;
    if (0 < lVar5) {
      __memcpy_chk(pvVar3,pvVar4,lVar5,0x4b0);
      pvVar4 = *(void **)self;
    }
    *(void **)self = pvVar3;
    *(long *)(((unsigned char *)self) + 8) = (long)pvVar3 + lVar5;
    *(long *)(((unsigned char *)self) + 0x10) = (long)pvVar3 + 0x4b0;
    if (pvVar4 != (void *)0x0) {
      lift_delete(pvVar4);
    }
  }
  this_00 = (void *)
            cocos2d_PoolManager_getInstance();
  puVar1 = (undefined8 *)(*(undefined8 **)((char *)this_00 + 8));
  local_60 = (AutoreleasePool *)(self);
  if (puVar1 == *(undefined8 **)((char *)this_00 + 0x10)) {
    lift_vector_push_back<cocos2d::AutoreleasePool*>(this_00,&local_60);
  }
  else {
    *puVar1 = (undefined8)(self);
    *(undefined8 **)((char *)this_00 + 8) = puVar1 + 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_AutoreleasePool_AutoreleasePool_7376c0(0x7376c0UL, (void *)static_cast<void (*)(AutoreleasePool *, void *)>(&cocos2d_AutoreleasePool_AutoreleasePool));
