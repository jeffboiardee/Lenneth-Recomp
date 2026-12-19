#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FrameBuffer @ 0x88d838

/* cocos2d_experimental_FrameBuffer_FrameBuffer() */

void __thiscall cocos2d_experimental_FrameBuffer_FrameBuffer(FrameBuffer *self)

{
  undefined *puVar1;
  void *p_Var2;
  long *plVar3;
  long lVar4;
  FrameBuffer *pFVar5;
  long *plVar6;
  long *plVar7;
  
  Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc3bd8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x14) = 0x1;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 0088d870 to 0088d883 has its CatchHandler @ 0088d970 */
  Color4F_Color4F((Color4F *)(((unsigned char *)self) + 0x18),0.0,0.0,0.0,1.0);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR__frameBuffers_00bc0348, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x48) = 0x0;
  plVar7 = (long *)(puVar1 + 8);
  plVar3 = (long *)*plVar7;
  if (plVar3 != (long *)0x0) {
    plVar6 = (long *)(puVar1 + 8);
    do {
      pFVar5 = (FrameBuffer *)plVar3[4];
      plVar7 = (long *)(plVar3);
      if (self <= pFVar5 && pFVar5 != self) {
        plVar6 = (long *)(plVar3);
        if ((long *)*plVar3 == (long *)0x0) {
          lVar4 = *plVar3;
          goto joined_r0x0088d914;
        }
        plVar3 = (long *)*plVar3;
      }
      else {
        if (self <= pFVar5) goto LAB_0088d8e8;
        plVar6 = (long *)(plVar3 + 1);
        plVar3 = (long *)*plVar6;
        if ((long *)*plVar6 == (long *)0x0) goto LAB_0088d8e8;
      }
    } while( true );
  }
  lVar4 = *plVar7;
  plVar6 = (long *)(plVar7);
joined_r0x0088d914:
  if (lVar4 == 0) {
                    /* try { // try from 0088d918 to 0088d923 has its CatchHandler @ 0088d96c */
    p_Var2 = (void *)(lift_new(0x28));
    *(FrameBuffer **)((char *)p_Var2 + 0x20) = self;
    *(undefined8 *)p_Var2 = 0;
    *(undefined8 *)((char *)p_Var2 + 8) = 0;
    *(long **)((char *)p_Var2 + 0x10) = plVar7;
    *plVar6 = (long)p_Var2;
    if (**(long **)puVar1 != 0) {
      *(long *)puVar1 = **(long **)puVar1;
      p_Var2 = (void *)*plVar6;
    }
    std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
              (*(void **)(puVar1 + 8),p_Var2);
    *(long *)(puVar1 + 0x10) = *(long *)(puVar1 + 0x10) + 1;
  }
  return;
LAB_0088d8e8:
  lVar4 = *plVar6;
  goto joined_r0x0088d914;
}


static lift_fn_register lift_reg_cocos2d_experimental_FrameBuffer_FrameBuffer(0x78d838UL, (void *)static_cast<void (*)(FrameBuffer *)>(&cocos2d_experimental_FrameBuffer_FrameBuffer));
