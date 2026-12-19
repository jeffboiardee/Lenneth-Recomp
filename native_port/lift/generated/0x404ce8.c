#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isDataKeyExists @ 0x404ce8

/* ss_ResourceManager_isDataKeyExists(lift_string const&) */

bool __thiscall ss_ResourceManager_isDataKeyExists(ResourceManager *self,void *param_1)

{
  ResourceManager *pRVar1;
  
  pRVar1 = (ResourceManager *)
           lift_tree_find((void
                       *)(((unsigned char *)self) + 0x10),param_1);
  return (void *)(((unsigned char *)self) + 0x18) != (void *)pRVar1;
}


static lift_fn_register lift_reg_ss_ResourceManager_isDataKeyExists(0x304ce8UL, (void *)static_cast<bool (*)(ResourceManager *, void *)>(&ss_ResourceManager_isDataKeyExists));
