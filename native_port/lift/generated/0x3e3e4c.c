#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003e51a8(char *, unsigned long, long, const char *);
// LoadSSBP @ 0x3e3e4c

/* CSSBPManager_LoadSSBP(int) */

CSprSSBP * __thiscall CSSBPManager_LoadSSBP(CSSBPManager *self,int param_1)

{
  undefined8 in_x2;
  CSprSSBP *this_00;
  
  if ((uint)param_1 < 0xc) {
    this_00 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + (long)param_1 * 8));
    if (this_00 == (CSprSSBP *)0x0) {
      this_00 = (CSprSSBP *)(lift_new(0xa0));
                    /* try { // try from 003e3e88 to 003e3ea7 has its CatchHandler @ 003e3ecc */
      CSprSSBP_init(this_00);
      FUN_003e51a8((char *)(((unsigned char *)this_00) + 0x11), (unsigned)(0x80), (long)(in_x2), (const char *)(((char **)&PTR_s_ssbp_camp_00b79278)[param_1]));
      *(undefined4 *)(((unsigned char *)this_00) + 0xc) = 0;
      ((unsigned char *)this_00)[0x91] = (unsigned char)0x1;
      *(CSprSSBP **)(((unsigned char *)self) + (long)param_1 * 8) = this_00;
    }
  }
  else {
    this_00 = (CSprSSBP *)0x0;
  }
  return this_00;
}

static lift_fn_register lift_reg_CSSBPManager_LoadSSBP_2e3e4c(0x2e3e4cUL, (void *)static_cast<CSprSSBP * (*)(CSSBPManager *, int)>(&CSSBPManager_LoadSSBP));
