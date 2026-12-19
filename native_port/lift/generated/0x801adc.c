#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNodeToParentAffineTransform @ 0x801adc

/* cocos2d_Node_getNodeToParentAffineTransform() const */

void __thiscall cocos2d_Node_getNodeToParentAffineTransform(Node *self)

{
  float *pfVar1;
  AffineTransform *in_x8;
  
  pfVar1 = (float *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3d8), self);
  cocos2d_GLToCGAffine(pfVar1,in_x8);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getNodeToParentAffineTransform(0x701adcUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getNodeToParentAffineTransform));
