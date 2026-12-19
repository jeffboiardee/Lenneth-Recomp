#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x82597c

/* cocos2d_FileUtils_init() */

undefined8 __thiscall cocos2d_FileUtils_init(FileUtils *self)

{
  lift_string *this_00;
  ulong *puVar1;
  long lVar2;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  this_00 = *(lift_string **)
             (((unsigned char *)self) + 0x50);
  if (this_00 ==
      *(lift_string **)
       (((unsigned char *)self) + 0x58)) {
    lift_vector_push_back<lift_string>((void
                *)(((unsigned char *)self) + 0x48),(void *)(((unsigned char *)self) + 0x60));
  }
  else {
                    /* try { // try from 008259b0 to 008259b7 has its CatchHandler @ 00825a70 */
    lift_string_basic_string(this_00,(void *)(((unsigned char *)self) + 0x60));
    *(lift_string **)
     (((unsigned char *)self) + 0x50) = ((unsigned char *)this_00) + 0x18;
  }
  lift_string_lift_string
            ((lift_string *)
             ((ulong *)((char *)frame_50 + 0x0)),"");
  puVar1 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x38));
  if ((void *)puVar1 < *(ulong **)(((unsigned char *)self) + 0x40)) {
    puVar1[2] = (ulong)(*((void **)((char *)frame_50 + 0x10)));
    puVar1[1] = (*((ulong *)((char *)frame_50 + 0x8)));
    *puVar1 = (*((ulong *)((char *)frame_50 + 0x0)));
    (*((ulong *)((char *)frame_50 + 0x8))) = 0;
    (*((void **)((char *)frame_50 + 0x10))) = (void *)0x0;
    (*((ulong *)((char *)frame_50 + 0x0))) = 0;
    *(ulong **)(((unsigned char *)self) + 0x38) = puVar1 + 3;
  }
  else {
                    /* try { // try from 00825a10 to 00825a17 has its CatchHandler @ 00825a54 */
    lift_vector_push_back<lift_string>((void
                *)(((unsigned char *)self) + 0x30),(void *)((ulong *)((char *)frame_50 + 0x0)));
    if (((*((ulong *)((char *)frame_50 + 0x0))) & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_FileUtils_init(0x72597cUL, (void *)static_cast<undefined8 (*)(FileUtils *)>(&cocos2d_FileUtils_init));
