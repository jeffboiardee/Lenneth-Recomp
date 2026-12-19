#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isVisitableByVisitingCamera @ 0x801088

/* cocos2d_Node_isVisitableByVisitingCamera() const */

bool __thiscall cocos2d_Node_isVisitableByVisitingCamera(Node *self)

{
  bool bVar1;
  long lVar2;
  
  lVar2 = (decltype(lVar2))cocos2d_Camera_getVisitingCamera();
  if (lVar2 == 0) {
    bVar1 = true;
  }
  else {
    bVar1 = (*(ushort *)(((unsigned char *)self) + 0x1fa) & *(ushort *)(lVar2 + 0x3f2)) != 0;
  }
  return bVar1;
}


static lift_fn_register lift_reg_cocos2d_Node_isVisitableByVisitingCamera(0x701088UL, (void *)static_cast<bool (*)(Node *)>(&cocos2d_Node_isVisitableByVisitingCamera));
