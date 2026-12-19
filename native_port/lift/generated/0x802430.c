#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getParentToNodeAffineTransform @ 0x802430

/* cocos2d_Node_getParentToNodeAffineTransform() const */

void __thiscall cocos2d_Node_getParentToNodeAffineTransform(Node *self)

{
  float *pfVar1;
  AffineTransform *in_x8;
  
  pfVar1 = (float *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x408), self);
  cocos2d_GLToCGAffine(pfVar1,in_x8);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getParentToNodeAffineTransform(0x702430UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getParentToNodeAffineTransform));
