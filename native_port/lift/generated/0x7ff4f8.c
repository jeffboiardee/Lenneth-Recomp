#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIgnoreAnchorPointForPosition @ 0x7ff4f8

/* cocos2d_Node_setIgnoreAnchorPointForPosition(bool) */

void __thiscall cocos2d_Node_setIgnoreAnchorPointForPosition(Node *self,bool param_1)

{
  if ((unsigned char)param_1 != ((unsigned char *)self)[0x1e2]) {
    ((unsigned char *)self)[0x1e2] = (unsigned char)param_1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setIgnoreAnchorPointForPosition(0x6ff4f8UL, (void *)static_cast<void (*)(Node *, bool)>(&cocos2d_Node_setIgnoreAnchorPointForPosition));
