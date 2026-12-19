#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AndroidStoreManager @ 0x3f33cc

/* fine_lib_AndroidStoreManager_AndroidStoreManager() */

void __thiscall fine_lib_AndroidStoreManager_AndroidStoreManager(AndroidStoreManager *self)

{
  *(undefined2 *)self = 0;
  ((unsigned char *)self)[2] = (unsigned char)0x0;
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 8),"");
                    /* try { // try from 003f3408 to 003f3413 has its CatchHandler @ 003f352c */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x20),"");
                    /* try { // try from 003f3418 to 003f3427 has its CatchHandler @ 003f350c */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x38),"");
                    /* try { // try from 003f342c to 003f343b has its CatchHandler @ 003f34ec */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x50),"");
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x70) = 0;
                    /* try { // try from 003f3448 to 003f3457 has its CatchHandler @ 003f34cc */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x78),"");
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
                    /* try { // try from 003f3460 to 003f346b has its CatchHandler @ 003f3484 */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x98),"");
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb0) = 0x0;
  return;
}


static lift_fn_register lift_reg_fine_lib_AndroidStoreManager_AndroidStoreManager(0x2f33ccUL, (void *)static_cast<void (*)(AndroidStoreManager *)>(&fine_lib_AndroidStoreManager_AndroidStoreManager));
