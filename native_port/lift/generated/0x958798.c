#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_error @ 0x958798

void lift_c_png_error__0x958798(long param_1,char *param_2) LIFT_C_LABEL("png_error");
void lift_c_png_error__0x958798(long param_1,char *param_2)

{
  FILE *param0;
  
  if ((param_1 != 0) && (*(void **)(param_1 + 0x118) != (void *)0x0)) {
    lift_icall((void *)(param_1 + 0x118));
  }
  if (param_2 == (char *)0x0) goto LAB_009587f8;
  do {
    param0 = (FILE *)((*(unsigned char **)&PTR___sF_00bc25d0) + 0x130);
    fprintf(param0,"libpng error: %s",param_2);
    fputc(10,param0);
    png_longjmp(param_1,1);
LAB_009587f8:
    param_2 = "undefined";
  } while( true );
}


static lift_fn_register lift_reg_lift_c_png_error__0x958798(0x858798UL, reinterpret_cast<void *>(&lift_c_png_error__0x958798));
