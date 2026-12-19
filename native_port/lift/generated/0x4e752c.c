#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e73e4(long param_1);
// ~XpTexClutMgr_Impl @ 0x4e752c

/* XpTexClutMgr_Impl_dtor() */

void __thiscall XpTexClutMgr_Impl_dtor(XpTexClutMgr_Impl *self)

{
  long lVar1;
  XpTexClutMgr_Impl *pXVar2;
  long lVar3;
  XpTexClutMgr_Impl *pXVar4;
  long lVar5;
  long *plVar6;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1800) + 0x10;
                    /* try { // try from 004e754c to 004e755b has its CatchHandler @ 004e7614 */
  glBindBuffer(0x8892,0);
  glGetError();
  pXVar4 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xcc808);
  FUN_004e73e4((long)(((unsigned char *)self) + 0xcc818));
  lVar3 = *(long *)pXVar4;
  plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0xcc810));
  pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xcc7f8);
  *(long **)(lVar3 + 8) = plVar6;
  *plVar6 = lVar3;
  lVar3 = -0x2000;
  *(XpTexClutMgr_Impl **)pXVar4 = pXVar4;
  *(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xcc810) = pXVar4;
  do {
    lVar1 = *(long *)pXVar2;
    plVar6 = (long *)(*(long **)(((unsigned char *)pXVar2) + 8));
    lVar3 = lVar3 + 0x10;
    *(long **)(lVar1 + 8) = plVar6;
    *plVar6 = lVar1;
    *(XpTexClutMgr_Impl **)pXVar2 = pXVar2;
    *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar2) + 8) = pXVar2;
    pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar2) + -0x10);
  } while (lVar3 != 0);
  lVar3 = 0xca800;
  do {
    pXVar4 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + lVar3 + -0x420);
    lVar5 = *(long *)pXVar4;
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + lVar3 + -0x418));
    lVar1 = lVar3 + -0x438;
    *(long **)(lVar5 + 8) = plVar6;
    *plVar6 = lVar5;
    pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + lVar3 + -0x430);
    *(XpTexClutMgr_Impl **)pXVar4 = pXVar4;
    *(XpTexClutMgr_Impl **)(((unsigned char *)self) + lVar3 + -0x418) = pXVar4;
    lVar5 = *(long *)pXVar2;
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + lVar3 + -0x428));
    *(long **)(lVar5 + 8) = plVar6;
    *plVar6 = lVar5;
    *(XpTexClutMgr_Impl **)pXVar2 = pXVar2;
    *(XpTexClutMgr_Impl **)(((unsigned char *)self) + lVar3 + -0x428) = pXVar2;
    lVar3 = lVar1;
  } while (lVar1 != 0);
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_dtor(0x3e752cUL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_dtor));
