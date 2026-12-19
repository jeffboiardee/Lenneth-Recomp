#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4cc884

/* FontCharManager_CHAR_DATA_update() */

bool __thiscall FontCharManager_CHAR_DATA_update(CHAR_DATA *self)

{
  int iVar1;
  
  if (((unsigned char *)self)[0xbb] == (unsigned char)0x0) {
    if ((((unsigned char *)self)[0xba] != 0) &&
       (iVar1 = ((unsigned char *)self)[0xba] - 1, ((unsigned char *)self)[0xba] = SUB41(iVar1,0), iVar1 == 0xf)) {
      FontCharManager_CHAR_DATA_releaseEdge(self);
      if (*(long *)(((unsigned char *)self) + 0x18) != 0) {
        forceDeleteCocosNode_Sprite((Sprite **)(((unsigned char *)self) + 0x18));
        *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
        *(undefined4 *)(((unsigned char *)self) + 0x9c) = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0xb9) = 0x0;
      }
    }
  }
  else {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xba) = 0x1e;
  }
  return ((unsigned char *)self)[0xba] != (unsigned char)0x0;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_update(0x3cc884UL, (void *)static_cast<bool (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_update));
