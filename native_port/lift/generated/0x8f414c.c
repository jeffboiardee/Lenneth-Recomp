#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ft_mem_free @ 0x8f414c

void ft_mem_free(long param_1,long param_2)

{
  if (param_2 != 0) {
    lift_icall((void *)(param_1 + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_ft_mem_free(0x7f414cUL, (void *)static_cast<void (*)(long, long)>(&ft_mem_free));
