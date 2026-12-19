#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ResourceSet @ 0x40d9d0

/* ss_ResourceSet_dtor() */

void __thiscall ss_ResourceSet_dtor(ResourceSet *self)

{
  AnimeCache *this_00;
  CellCache *this_01;
  EffectCache *this_02;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2ab8) + 0x10;
  if (((unsigned char *)self)[0x10] != (unsigned char)0x0) {
    if (*(void **)(((unsigned char *)self) + 8) != (void *)0x0) {
      lift_delete(*(void **)(((unsigned char *)self) + 8));
    }
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  }
  this_00 = (AnimeCache *)(*(AnimeCache **)(((unsigned char *)self) + 0x28));
  if (this_00 != (AnimeCache *)0x0) {
                    /* try { // try from 0040da10 to 0040da17 has its CatchHandler @ 0040da94 */
    ss_AnimeCache_releseReference(this_00);
    lift_tree_destroy((void
               *)this_00,*(__tree_node **)(((unsigned char *)this_00) + 8));
    lift_delete(this_00);
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  }
  this_01 = (CellCache *)(*(CellCache **)(((unsigned char *)self) + 0x20));
  if (this_01 != (CellCache *)0x0) {
    ss_CellCache_dtor(this_01);
    lift_delete(this_01);
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  }
  this_02 = (EffectCache *)(*(EffectCache **)(((unsigned char *)self) + 0x18));
  if (this_02 != (EffectCache *)0x0) {
                    /* try { // try from 0040da54 to 0040da5b has its CatchHandler @ 0040da80 */
    ss_EffectCache_releseReference(this_02);
    lift_tree_destroy((void
               *)this_02,*(__tree_node **)(((unsigned char *)this_02) + 8));
    lift_delete(this_02);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  }
  return;
}


static lift_fn_register lift_reg_ss_ResourceSet_dtor(0x30d9d0UL, (void *)static_cast<void (*)(ResourceSet *)>(&ss_ResourceSet_dtor));
