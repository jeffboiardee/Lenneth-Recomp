#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x553020

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Field_movie_field_initvars_init() */

extern "C" void Field_movie_field_initvars_init(void)

{
  undefined *puVar1;
  MovieImgToTexture *self;
  
  self = (Field_movie_field_initvars_decltype(self))lift_load(&DAT_00d48f40, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_fieldMovieSize_00bc50f0, 0, 8);
  DAT_00d48f48 = 0;
  DAT_00d48f80 = 0;
  DAT_00d48f84 = 0;
  DAT_00d48f7c = 0;
  _DAT_00d48f54 = 0;
  _DAT_00d48f4c = 0;
  uRam0000000000d48f64 = 0;
  _DAT_00d48f5c = 0;
  uRam0000000000d48f74 = 0;
  _DAT_00d48f6c = 0;
  *(undefined8 *)lift_load(&PTR_fieldMovieBuff_00bc49f0, 0, 8) = 0;
  DAT_00d48f38 = 0;
  DAT_00d48f8c = 0;
  *(undefined4 *)puVar1 = 0;
  DAT_00d48f88 = 0;
  DAT_00d48f90 = 0;
  DAT_00d48f98 = 0;
  DAT_00d48fa0 = 0;
  DAT_00d48fb0 = 0;
  if (self != (MovieImgToTexture *)0x0) {
    MovieImgToTexture_dtor(self);
    lift_delete(self);
  }
  *(uint64_t *)&DAT_00d48f40 = (uint64_t)((MovieImgToTexture *)0x0);
  DAT_00d48f34 = 0;
  return;
}


static lift_fn_register lift_reg_Field_movie_field_initvars_init(0x453020UL, (void *)static_cast<void (*)()>(&Field_movie_field_initvars_init));
