#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Ascii16Out @ 0x503024

/* Camp_Ascii16Out(windowdata_tag*, char const*, int, unsigned char) */

undefined8 Camp_Ascii16Out(windowdata_tag *param_1,char *param_2,int param_3,uchar param_4)

{
  return 0;
}


static lift_fn_register lift_reg_Camp_Ascii16Out(0x403024UL, (void *)static_cast<undefined8 (*)(windowdata_tag *, char *, int, uchar)>(&Camp_Ascii16Out));
